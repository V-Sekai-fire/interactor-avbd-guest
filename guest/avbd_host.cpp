#include <cstdio>
#include <cstdlib>
// SPDX-FileCopyrightText: 2026 K. S. Ernest (iFire) Lee
// SPDX-License-Identifier: MIT
// The Lean engine's hook into the Slang AVBD kernel: double state in, float deltas through the kernel, double out;
// the contact records stay float bytes and are updated in place.
// The host sizes every buffer; slangc's per-access check and clamp would only cost.
#define SLANG_BOUND_CHECK(index, count)
#include "avbd_solve.cpp"
#include <lean/lean.h>
#include <cmath>
#include <cstdlib>

namespace {
constexpr size_t BODY = 32, CONTACT = 46, KBODY = 32;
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
// Spike: AVBD_MODE 1 block-Jacobi over AVBD_K blocks, 2 coloured Gauss-Seidel; the largest colour count is printed at exit.
int spikeMode = -1, spikeK = 1, spikeColours = 0;
int envInt(const char *s, int d) { if (!s) return d; int v = 0; while (*s >= '0' && *s <= '9') v = v * 10 + (*s++ - '0'); return v; }
void spikeReport() { if (spikeMode >= 2) fprintf(stderr, "colours_max %d\n", spikeColours); }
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
	if (spikeMode < 0) {
		const char *m = getenv("AVBD_MODE"), *k = getenv("AVBD_K");
		spikeMode = envInt(m, 0);
		spikeK = envInt(k, 1);
		atexit(spikeReport);
	}
	sizes.resize(8);
	sizes[0] = int32_t(count); sizes[1] = int32_t(contacts); sizes[2] = int32_t(iterations); sizes[3] = 0;
	sizes[4] = spikeMode; sizes[5] = spikeK; sizes[6] = 0;
	colour.resize(count + 2 + 64);
	params.resize(8);
	params[0] = float(p[1]); params[1] = float(p[2]); params[2] = float(p[3]); params[3] = float(p[4]);
	params[4] = float(p[5] * p[5]); params[5] = float(p[6]); params[6] = float(p[0]); params[7] = float(p[7]);
	GlobalParams_0 g{{body.data(), body.size()}, {contact, contacts * CONTACT}, {offsets.data(), offsets.size()},
		{list.data(), list.size()}, {sizes.data(), sizes.size()}, {params.data(), params.size()}, {cursor.data(), cursor.size()},
		{cvc.data(), cvc.size()}, {kf.data(), kf.size()}, {colour.data(), colour.size()}};
	ComputeVaryingInput v{};
	v.endGroupID = {1, 1, 1};
	main_0(&v, nullptr, &g);
	if (sizes[6] > spikeColours) spikeColours = sizes[6];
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
	}
	lean_object *pair = lean_alloc_ctor(0, 2, 0);
	lean_ctor_set(pair, 0, s);
	lean_ctor_set(pair, 1, r);
	return pair;
}
