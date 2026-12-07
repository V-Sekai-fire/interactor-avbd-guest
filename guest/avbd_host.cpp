// SPDX-FileCopyrightText: 2026 K. S. Ernest (iFire) Lee
// SPDX-License-Identifier: MIT
// The Lean engine's hook into the Slang AVBD kernel: double state in, float deltas through the kernel, double out;
// the contact records stay float bytes and are updated in place.
// The host sizes every buffer; slangc's per-access check and clamp would only cost.
#define SLANG_BOUND_CHECK(index, count)
#include "avbd_solve.cpp"
#include <lean/lean.h>
#include "cube_layout.h"
#include <atomic>
#include <cmath>
#include <cstdlib>
#include <pthread.h>
#if defined(__x86_64__)
#include <immintrin.h>
#endif

namespace {
using cube_layout::BODY;
constexpr size_t CONTACT = 46, KBODY = 32;
/// A buffer that only grows, so steady ticks allocate nothing.
template <typename T> struct Grow {
	T *ptr = nullptr;
	size_t n = 0, cap = 0;
	void resize(size_t want) {
		if (want > cap) { cap = want * 2; ptr = static_cast<T *>(realloc(ptr, cap * sizeof(T))); }
		n = want;
	}
	T *data() { return ptr; }
	size_t size() const { return n; }
	T &operator[](size_t i) { return ptr[i]; }
};
Grow<float> body, params, cvc, kf;
Grow<int32_t> offsets, list, sizes, cursor, colour;

int environmentNumber(const char *name, int fallback) {
	const char *text = getenv(name);
	if (!text || !*text) return fallback;
	int value = 0;
	while (*text >= '0' && *text <= '9') value = value * 10 + (*text++ - '0');
	return value;
}

// Spike: block-coloured Gauss-Seidel over AVBD_THREADS cores. The bodies split into AVBD_K contiguous index blocks;
// blocks are coloured greedily, in block order, over the pair contacts between them. Every block of one colour runs
// at the same time (no contact joins two of them), so the answer depends on K and never on the core count.
struct Sweep {
	int threads = 1, blocks = 1;
	static constexpr int MAX_THREADS = 64;
	pthread_t workers[MAX_THREADS];
	std::atomic<uint32_t> generation{0}, arrived{0};
	std::atomic<bool> stop{false};
	// The job every core runs: phase 1 (one colour's blocks) or 2 (a share of the duals).
	int phase = 0, sweep = 0, activeColour = 0, contactCount = 0;
	Grow<int32_t> blockStart, blockColour;
	Grow<int32_t> threadSizes[MAX_THREADS];
	GlobalParams_0 shared{};

	static void pause() {
#if defined(__x86_64__)
		_mm_pause();
#endif
	}
	void runShare(int thread) {
		Grow<int32_t> &mine = threadSizes[thread];
		GlobalParams_0 g = shared;
		g.sizes_0 = {mine.data(), mine.size()};
		for (int j = 0; j < 4; j++) mine[j] = sizes[j];
		mine[4] = phase;
		mine[7] = sweep;
		ComputeVaryingInput v{};
		v.endGroupID = {1, 1, 1};
		switch (phase) {
		case 1: {
			int nth = 0;
			for (int b = 0; b < blocks; b++) {
				if (blockColour[b] != activeColour) continue;
				if (nth++ % threads != thread) continue;
				mine[5] = blockStart[b];
				mine[6] = blockStart[b + 1];
				main_0(&v, nullptr, &g);
			}
			break;
		}
		case 2:
			mine[5] = int32_t(int64_t(contactCount) * thread / threads);
			mine[6] = int32_t(int64_t(contactCount) * (thread + 1) / threads);
			main_0(&v, nullptr, &g);
			break;
		}
	}
	void work(int thread) {
		uint32_t seen = 0;
		while (true) {
			uint32_t now;
			while ((now = generation.load(std::memory_order_acquire)) == seen) {
				if (stop.load(std::memory_order_relaxed)) return;
				pause();
			}
			seen = now;
			runShare(thread);
			arrived.fetch_add(1, std::memory_order_acq_rel);
		}
	}
	// Every core runs the current job; returns when all are done.
	void runAll() {
		arrived.store(0, std::memory_order_relaxed);
		generation.fetch_add(1, std::memory_order_acq_rel);
		runShare(0);
		while (arrived.load(std::memory_order_acquire) != uint32_t(threads - 1)) pause();
	}
	void start() {
		threads = environmentNumber("AVBD_THREADS", 1);
		blocks = environmentNumber("AVBD_K", 1);
		if (threads < 1) threads = 1;
		if (threads > MAX_THREADS) threads = MAX_THREADS;
		if (blocks < 1) blocks = 1;
		for (int t = 0; t < threads; t++) { threadSizes[t].resize(10); for (int j = 0; j < 10; j++) threadSizes[t][j] = 0; }
		for (int t = 1; t < threads; t++) {
			starts[t] = {this, t};
			pthread_create(&workers[t], nullptr, [](void *argument) -> void * {
				auto *start = static_cast<Start *>(argument);
				start->sweep->work(start->thread);
				return nullptr;
			}, &starts[t]);
		}
	}
	struct Start { Sweep *sweep; int thread; };
	Start starts[MAX_THREADS];
};
Sweep *sweepState = nullptr;
}

extern "C" lean_obj_res cube_avbd_solve(lean_obj_arg state, lean_obj_arg records, size_t count, size_t contacts,
		size_t iterations, b_lean_obj_arg paramArray) {
	lean_object *s = lean_is_exclusive(state) ? state : lean_copy_float_array(state);
	lean_object *r = lean_is_exclusive(records) ? records : lean_copy_byte_array(records);
	float *contact = reinterpret_cast<float *>(lean_sarray_cptr(r));
	double *d = lean_float_array_cptr(s);
	const double *p = lean_float_array_cptr(paramArray); // dt, alpha, beta, penalty max, stick, quantum, bound, gravity
	const double inverseH2 = 1.0 / (p[0] * p[0]);
	body.resize((count + 1) * KBODY);
	for (size_t i = 0; i <= count; i++) {
		const double *b = d + i * BODY;
		float *k = body.data() + i * KBODY;
		for (size_t j = 0; j < KBODY; j++) k[j] = 0;
		for (int j = 0; j < 4; j++) k[3 + j] = k[7 + j] = float(b[3 + j]);
		for (int j = 0; j < 6; j++) k[24 + j] = float(b[7 + j]);
		k[30] = float(b[28]);
		k[18] = float(b[30] * inverseH2);
		k[19] = float(b[31] * inverseH2);
	}
	cvc.resize(contacts * 3 + 1);
	kf.resize(contacts * 12 + 1);
	offsets.resize(count + 2);
	cursor.resize(count + 2);
	list.resize(contacts * 2 + 1);
	if (!sweepState) { sweepState = new Sweep; sweepState->start(); }
	Sweep &sweep = *sweepState;
	sizes.resize(10);
	for (int j = 0; j < 10; j++) sizes[j] = 0;
	sizes[0] = int32_t(count); sizes[1] = int32_t(contacts); sizes[2] = int32_t(iterations); sizes[3] = 0;
	sizes[4] = 4;
	colour.resize(count + 2);
	for (size_t i = 0; i < count + 2; i++) colour[i] = 0;
	const int blocks = sweep.blocks < int(count) ? sweep.blocks : int(count > 0 ? count : 1);
	int colours = 1;
	if (blocks > 1) {
		auto blockOf = [&](size_t i) { return int(i * size_t(blocks) / count); };
		sweep.blockStart.resize(blocks + 1);
		for (int b = 0; b <= blocks; b++) sweep.blockStart[b] = int(count);
		for (size_t i = count; i-- > 0;) sweep.blockStart[blockOf(i)] = int(i);
		sweep.blockColour.resize(blocks);
		for (int b = 0; b < blocks; b++) sweep.blockColour[b] = 0;
		for (int b = 0; b < blocks; b++) {
			uint64_t taken = 0;
			for (size_t c = 0; c < contacts; c++) {
				size_t ea = size_t(contact[c * CONTACT]), eb = size_t(contact[c * CONTACT + 1]);
				if (ea >= count || eb >= count) continue;
				int ba = blockOf(ea), bb = blockOf(eb);
				if (ba == b && bb < b) taken |= uint64_t(1) << sweep.blockColour[bb];
				if (bb == b && ba < b) taken |= uint64_t(1) << sweep.blockColour[ba];
			}
			int c = 0;
			while (taken >> c & 1) c++;
			sweep.blockColour[b] = c;
			if (c + 1 > colours) colours = c + 1;
		}
		for (size_t i = 0; i < count; i++) colour[i] = sweep.blockColour[blockOf(i)];
		sweep.blocks = blocks;
	}
	params.resize(8);
	params[0] = float(p[1]); params[1] = float(p[2]); params[2] = float(p[3]); params[3] = float(p[4]);
	params[4] = float(p[5] * p[5]); params[5] = float(p[6]); params[6] = float(p[0]); params[7] = float(p[7]);
	GlobalParams_0 g{{body.data(), body.size()}, {contact, contacts * CONTACT}, {offsets.data(), offsets.size()},
		{list.data(), list.size()}, {sizes.data(), sizes.size()}, {params.data(), params.size()}, {cursor.data(), cursor.size()},
		{cvc.data(), cvc.size()}, {kf.data(), kf.size()}, {colour.data(), colour.size()}};
	ComputeVaryingInput v{};
	v.endGroupID = {1, 1, 1};
	if (blocks <= 1) {
		main_0(&v, nullptr, &g);
	} else {
		sizes[4] = 0;
		main_0(&v, nullptr, &g);
		sweep.shared = g;
		sweep.contactCount = int(contacts);
		int it = 0;
		bool moved = true;
		while (it < int(iterations) && moved) {
			moved = false;
			sweep.sweep = it;
			sweep.phase = 1;
			for (int t = 0; t < sweep.threads; t++) sweep.threadSizes[t][8] = 0;
			for (int c = 0; c < colours; c++) {
				sweep.activeColour = c;
				sweep.runAll();
			}
			for (int t = 0; t < sweep.threads; t++) moved = moved || sweep.threadSizes[t][8] != 0;
			sweep.phase = 2;
			sweep.runAll();
			it++;
		}
		sizes[4] = 3;
		sizes[7] = it;
		main_0(&v, nullptr, &g);
	}
	// The kernel ran the step's start and end too: write back the pose, the velocities, and the step-start pose
	// and last velocity the next step reads.
	for (size_t i = 0; i < count; i++) {
		double *b = d + i * BODY;
		const float *k = body.data() + i * KBODY;
		for (int j = 0; j < 3; j++) { b[13 + j] = b[j]; b[27 + j] = b[7 + j]; }
		for (int j = 0; j < 4; j++) b[16 + j] = b[3 + j];
		for (int j = 0; j < 3; j++) b[j] = b[j] + double(k[j]);
		for (int j = 0; j < 4; j++) b[3 + j] = double(k[3 + j]);
		for (int j = 0; j < 6; j++) b[7 + j] = double(k[24 + j]);
		cube_layout::carry(b);
	}
	lean_object *pair = lean_alloc_ctor(0, 2, 0);
	lean_ctor_set(pair, 0, s);
	lean_ctor_set(pair, 1, r);
	return pair;
}
