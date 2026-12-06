// SPDX-FileCopyrightText: 2026 K. S. Ernest (iFire) Lee
// SPDX-License-Identifier: MIT
// The Lean engine's hook into the Slang contact-build kernel. Lean queues candidate cube pairs; the kernel runs the
// cube-cube and floor narrowphase and returns the 46-float contact records as float bytes, which stay float between
// the kernels and are last step's records here.
#define SLANG_BOUND_CHECK(index, count)
#define _main_0 contacts__main_0
#define main_0 contacts_main_0
#define main_0_Group contacts_main_0_Group
#define main_0_Thread contacts_main_0_Thread
#define GlobalParams_0 ContactsGlobalParams_0
#define KernelContext_0 ContactsKernelContext_0
#include "avbd_contacts.cpp"
#include <lean/lean.h>
#include "cube_layout.h"
#include <cstdlib>
#include <cstring>

namespace {
using cube_layout::BODY;
using cube_layout::CELL;
constexpr size_t CONTACT = 46, KREQUEST = 16;
template <typename T> struct Grow {
	T *ptr = nullptr;
	size_t n = 0, cap = 0;
	void resize(size_t want) {
		if (want > cap) { cap = want * 2; ptr = static_cast<T *>(realloc(ptr, cap * sizeof(T))); }
		n = want;
	}
};
Grow<float> request, rotation, params;
Grow<int32_t> range, sizes, oldFloorEmpty;
Grow<float> floorIn, pairIn, poly;
Grow<int32_t> pairIds, newMan, manOut, manCur;
}

// Returns (records, floor ranges, manifolds). Lean's sweep queues candidate pairs (a < b, packed a * 65536 + b); the
// kernel runs their narrowphase, appends the floor contacts after them, and reports each cube's floor contacts
// (first, count) and each touching pair's manifold (b, first, count) bucketed by a, for the next step's match.
extern "C" lean_obj_res cube_build_contacts(b_lean_obj_arg state, b_lean_obj_arg oldRecords, b_lean_obj_arg oldFloor,
		b_lean_obj_arg oldManifolds, b_lean_obj_arg pairs, size_t count, size_t oldContacts, b_lean_obj_arg paramArray) {
	const double *d = lean_float_array_cptr(state);
	const size_t npairs = lean_array_size(pairs);
	const size_t most = 4 * npairs + 4 * count;
	request.resize(most * KREQUEST + 1);
	range.resize(most * 2 + 1);
	pairIds.resize(npairs * 2 + 1);
	pairIn.resize(npairs * 4 + 4);
	newMan.resize(npairs * 4 + 4);
	manOut.resize(count + 2 + npairs * 3 + 3);
	manCur.resize(count + 2);
	poly.resize(160);
	for (size_t r = 0; r < npairs; r++) {
		size_t packed = lean_unbox(lean_array_get_core(pairs, r));
		size_t a = packed >> 16, b = packed & 65535;
		pairIds.ptr[r * 2] = int32_t(a);
		pairIds.ptr[r * 2 + 1] = int32_t(b);
		for (int j = 0; j < 3; j++) pairIn.ptr[r * 4 + j] = float(cube_layout::cellDelta(d + a * BODY, d + b * BODY, j));
		pairIn.ptr[r * 4 + 3] = 0;
	}
	rotation.resize((count + 1) * 4);
	for (size_t i = 0; i <= count; i++)
		for (int j = 0; j < 4; j++) rotation.ptr[i * 4 + j] = float(d[i * BODY + 3 + j]);
	// Per cube: its position less the floor's (a small difference, so float holds it) and its height over the floor's
	// top, which lies the floor's half thickness (params[9]) above its centre.
	const double *fl = d + count * BODY;
	const double floorHalf = lean_float_array_cptr(paramArray)[9];
	floorIn.resize(count * 4 + 1);
	for (size_t i = 0; i < count; i++) {
		for (int j = 0; j < 3; j++) floorIn.ptr[i * 4 + j] = float(cube_layout::cellDelta(fl, d + i * BODY, j));
		floorIn.ptr[i * 4 + 3] = float(cube_layout::cellDelta(fl, d + i * BODY, 1) - floorHalf);
	}
	const int32_t *oldF;
	if (lean_sarray_size(oldFloor) >= count * 2 * sizeof(int32_t)) {
		oldF = reinterpret_cast<const int32_t *>(lean_sarray_cptr(oldFloor));
	} else {
		oldFloorEmpty.resize(count * 2 + 1);
		for (size_t i = 0; i < count * 2; i++) oldFloorEmpty.ptr[i] = 0;
		oldF = oldFloorEmpty.ptr;
	}
	// Last step's manifold buckets (offsets per body, then entries) when they are of this many cubes; a reset
	// starts empty.
	const size_t oldInts = lean_sarray_size(oldManifolds) / sizeof(int32_t);
	const bool oldValid = oldInts >= count + 2 &&
		size_t(reinterpret_cast<const int32_t *>(lean_sarray_cptr(oldManifolds))[count + 1]) * 3 + count + 2 == oldInts;
	lean_object *floors = lean_alloc_sarray(1, count * 2 * sizeof(int32_t), count * 2 * sizeof(int32_t));
	float *old = reinterpret_cast<float *>(lean_sarray_cptr(oldRecords));
	lean_object *records = lean_alloc_sarray(1, 0, most * CONTACT * sizeof(float));
	float *out = reinterpret_cast<float *>(lean_sarray_cptr(records));
	sizes.resize(4);
	sizes.ptr[0] = int32_t(npairs);
	sizes.ptr[1] = int32_t(count);
	sizes.ptr[2] = oldValid ? 1 : 0;
	sizes.ptr[3] = 0;
	const double *p = lean_float_array_cptr(paramArray);
	params.resize(10);
	for (int j = 0; j < 10; j++) params.ptr[j] = float(p[j]);
	ContactsGlobalParams_0 g{{request.ptr, request.n}, {range.ptr, range.n},
		{reinterpret_cast<Vector<float, 4> *>(rotation.ptr), count + 1}, {old, oldContacts * CONTACT}, {out, most * CONTACT},
		{sizes.ptr, sizes.n}, {params.ptr, params.n}, {reinterpret_cast<Vector<float, 4> *>(floorIn.ptr), count},
		{const_cast<int32_t *>(oldF), count * 2}, {reinterpret_cast<int32_t *>(lean_sarray_cptr(floors)), count * 2},
		{pairIds.ptr, pairIds.n}, {reinterpret_cast<Vector<float, 4> *>(pairIn.ptr), npairs + 1},
		{const_cast<int32_t *>(reinterpret_cast<const int32_t *>(lean_sarray_cptr(oldManifolds))), oldInts},
		{newMan.ptr, newMan.n}, {poly.ptr, poly.n}, {manOut.ptr, manOut.n}, {manCur.ptr, manCur.n}};
	ComputeVaryingInput v{};
	v.endGroupID = {1, 1, 1};
	contacts_main_0(&v, nullptr, &g);
	lean_to_sarray(records)->m_size = size_t(sizes.ptr[0]) * CONTACT * sizeof(float);
	// The kernel bucketed this step's manifolds by body a (a counting sort): offsets per body, then entries.
	const size_t manInts = count + 2 + size_t(sizes.ptr[3]) * 3;
	lean_object *manifolds = lean_alloc_sarray(1, manInts * sizeof(int32_t), manInts * sizeof(int32_t));
	memcpy(lean_sarray_cptr(manifolds), manOut.ptr, manInts * sizeof(int32_t));
	lean_object *rest = lean_alloc_ctor(0, 2, 0);
	lean_ctor_set(rest, 0, floors);
	lean_ctor_set(rest, 1, manifolds);
	lean_object *triple = lean_alloc_ctor(0, 2, 0);
	lean_ctor_set(triple, 0, records);
	lean_ctor_set(triple, 1, rest);
	return triple;
}

// The first n doubles of a FloatArray, copied in one go (Lean's FloatArray has no extract), with room for capacity
// doubles so the requests pushed after them do not regrow it.
extern "C" lean_obj_res cube_float_prefix(b_lean_obj_arg s, size_t n, size_t capacity) {
	lean_object *r = lean_alloc_sarray(sizeof(double), n, capacity < n ? n : capacity);
	memcpy(lean_float_array_cptr(r), lean_float_array_cptr(s), n * sizeof(double));
	return r;
}

// The state digest (FNV-style mix over each body's 13 state doubles) and the packet's body records, written in
// one pass rather than a byte at a time.
static inline uint64_t cube_mix(uint64_t hash, uint64_t bits) {
	uint64_t h = (hash ^ bits) * 0x100000001b3ull;
	return h ^ (h >> 29);
}

extern "C" uint64_t cube_digest(b_lean_obj_arg state, size_t count, size_t stride) {
	const double *d = lean_float_array_cptr(state);
	uint64_t hash = 0x9e3779b97f4a7c15ull;
	for (size_t i = 0; i < count; i++)
	{
		for (size_t k = 0; k < 13; k++) {
			uint64_t bits;
			memcpy(&bits, d + i * stride + k, 8);
			hash = cube_mix(hash, bits);
		}
		// The cell, only when it is not the origin's, so scenes near the origin keep their digests.
		for (size_t k = 0; k < 3; k++)
			if (d[i * stride + CELL + k] != 0) {
				uint64_t bits;
				memcpy(&bits, d + i * stride + CELL + k, 8);
				hash = cube_mix(hash, bits ^ (k + 1));
			}
	}
	return hash;
}

extern "C" lean_obj_res cube_emit_bodies(lean_obj_arg bytes, b_lean_obj_arg state, size_t count, size_t stride,
		b_lean_obj_arg flags) {
	size_t n = lean_sarray_size(bytes), m = n + 64 * count;
	lean_object *r = lean_alloc_sarray(1, m, m);
	uint8_t *t = lean_sarray_cptr(r);
	memcpy(t, lean_sarray_cptr(bytes), n);
	lean_dec(bytes);
	const double *d = lean_float_array_cptr(state);
	for (size_t i = 0; i < count; i++) {
		const double *b = d + i * stride;
		double w = b[3], x = b[4], y = b[5], z = b[6];
		double inv = 1.0 / sqrt(w * w + x * x + y * y + z * z);
		double rec[7] = {b[CELL] + b[0], b[CELL + 1] + b[1], b[CELL + 2] + b[2], w * inv, x * inv, y * inv, z * inv};
		uint32_t tail[2] = {uint32_t(i + 1), lean_unbox_uint32(lean_array_get_core(flags, i))};
		memcpy(t + n + 64 * i, rec, 56);
		memcpy(t + n + 64 * i + 56, tail, 8);
	}
	return r;
}

// The oracle's view of the records: appended to the body state as doubles, and read back from it as floats.
extern "C" lean_obj_res cube_append_records(lean_obj_arg state, b_lean_obj_arg records) {
	size_t n = lean_sarray_size(state), m = lean_sarray_size(records) / sizeof(float);
	lean_object *r = lean_alloc_sarray(sizeof(double), n + m, n + m);
	double *t = lean_float_array_cptr(r);
	memcpy(t, lean_float_array_cptr(state), n * sizeof(double));
	lean_dec(state);
	const float *f = reinterpret_cast<const float *>(lean_sarray_cptr(records));
	for (size_t i = 0; i < m; i++) t[n + i] = double(f[i]);
	return r;
}

extern "C" lean_obj_res cube_records_of(b_lean_obj_arg state, size_t start, size_t n) {
	lean_object *r = lean_alloc_sarray(1, n * sizeof(float), n * sizeof(float));
	float *f = reinterpret_cast<float *>(lean_sarray_cptr(r));
	const double *d = lean_float_array_cptr(state) + start;
	for (size_t i = 0; i < n; i++) f[i] = float(d[i]);
	return r;
}

// Carries each body's whole metres past cube_layout::CARRY into its cell (reset and the Lean oracle's step).
extern "C" lean_obj_res cube_carry_cells(lean_obj_arg state, size_t bodies) {
	lean_object *s = lean_is_exclusive(state) ? state : lean_copy_float_array(state);
	double *d = lean_float_array_cptr(s);
	for (size_t i = 0; i < bodies; i++) cube_layout::carry(d + i * BODY);
	return s;
}
