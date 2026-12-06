// SPDX-FileCopyrightText: 2026 K. S. Ernest (iFire) Lee
// SPDX-License-Identifier: MIT
// The Lean engine's hook into the Slang contact-build kernel. Lean queues 13-float requests after the body
// region (a, b, normal a->b, xA, xB, first and count of the old contacts to match); this returns the 46-float
// contact records as float bytes, which stay float between the kernels and are last step's records here.
#define SLANG_BOUND_CHECK(index, count)
#define _main_0 contacts__main_0
#define main_0 contacts_main_0
#define main_0_Group contacts_main_0_Group
#define main_0_Thread contacts_main_0_Thread
#define GlobalParams_0 ContactsGlobalParams_0
#define KernelContext_0 ContactsKernelContext_0
#include "avbd_contacts.cpp"
#include <lean/lean.h>
#include <cstdlib>
#include <cstring>

namespace {
constexpr size_t BODY = 32, CONTACT = 46, REQUEST = 13, KREQUEST = 16;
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
Grow<float> floorIn;
}

// Returns (records, floor ranges): the kernel appends the floor contacts after Lean's pair requests, and reports each
// cube's floor contacts (first, count) for the next step's match.
extern "C" lean_obj_res cube_build_contacts(b_lean_obj_arg state, b_lean_obj_arg oldRecords, b_lean_obj_arg oldFloor,
		size_t count, size_t oldContacts, size_t requests, b_lean_obj_arg paramArray) {
	const double *d = lean_float_array_cptr(state);
	const size_t bodyEnd = (count + 1) * BODY;
	const size_t most = requests + 4 * count;
	request.resize(most * KREQUEST + 1);
	range.resize(most * 2 + 1);
	for (size_t r = 0; r < requests; r++) {
		const double *q = d + bodyEnd + r * REQUEST;
		size_t a = size_t(q[0]), b = size_t(q[1]);
		const double *pa = d + a * BODY, *pb = d + b * BODY;
		float *k = request.ptr + r * KREQUEST;
		k[0] = float(q[0]); k[1] = float(q[1]);
		for (int j = 0; j < 3; j++) {
			k[2 + j] = float(-q[2 + j]);
			k[5 + j] = float(q[5 + j] - pa[j]);
			k[8 + j] = float(q[8 + j] - pb[j]);
			k[11 + j] = float(pa[j] - pb[j]);
		}
		k[14] = k[15] = 0;
		range.ptr[r * 2] = int32_t(q[11]);
		range.ptr[r * 2 + 1] = int32_t(q[12]);
	}
	rotation.resize((count + 1) * 4);
	for (size_t i = 0; i <= count; i++)
		for (int j = 0; j < 4; j++) rotation.ptr[i * 4 + j] = float(d[i * BODY + 3 + j]);
	// Per cube: its position less the floor's (a small difference, so float holds it) and its height.
	const double *fl = d + count * BODY;
	floorIn.resize(count * 4 + 1);
	for (size_t i = 0; i < count; i++) {
		for (int j = 0; j < 3; j++) floorIn.ptr[i * 4 + j] = float(d[i * BODY + j] - fl[j]);
		floorIn.ptr[i * 4 + 3] = float(d[i * BODY + 1]);
	}
	const int32_t *oldF;
	if (lean_sarray_size(oldFloor) >= count * 2 * sizeof(int32_t)) {
		oldF = reinterpret_cast<const int32_t *>(lean_sarray_cptr(oldFloor));
	} else {
		oldFloorEmpty.resize(count * 2 + 1);
		for (size_t i = 0; i < count * 2; i++) oldFloorEmpty.ptr[i] = 0;
		oldF = oldFloorEmpty.ptr;
	}
	lean_object *floors = lean_alloc_sarray(1, count * 2 * sizeof(int32_t), count * 2 * sizeof(int32_t));
	float *old = reinterpret_cast<float *>(lean_sarray_cptr(oldRecords));
	lean_object *records = lean_alloc_sarray(1, 0, most * CONTACT * sizeof(float));
	float *out = reinterpret_cast<float *>(lean_sarray_cptr(records));
	sizes.resize(2);
	sizes.ptr[0] = int32_t(requests);
	sizes.ptr[1] = int32_t(count);
	const double *p = lean_float_array_cptr(paramArray);
	params.resize(10);
	for (int j = 0; j < 9; j++) params.ptr[j] = float(p[j]);
	params.ptr[9] = float(-fl[1]);
	ContactsGlobalParams_0 g{{request.ptr, request.n}, {range.ptr, range.n},
		{reinterpret_cast<Vector<float, 4> *>(rotation.ptr), count + 1}, {old, oldContacts * CONTACT}, {out, most * CONTACT},
		{sizes.ptr, sizes.n}, {params.ptr, params.n}, {reinterpret_cast<Vector<float, 4> *>(floorIn.ptr), count},
		{const_cast<int32_t *>(oldF), count * 2}, {reinterpret_cast<int32_t *>(lean_sarray_cptr(floors)), count * 2}};
	ComputeVaryingInput v{};
	v.endGroupID = {1, 1, 1};
	contacts_main_0(&v, nullptr, &g);
	lean_to_sarray(records)->m_size = size_t(sizes.ptr[0]) * CONTACT * sizeof(float);
	lean_object *pair = lean_alloc_ctor(0, 2, 0);
	lean_ctor_set(pair, 0, records);
	lean_ctor_set(pair, 1, floors);
	return pair;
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
		for (size_t k = 0; k < 13; k++) {
			uint64_t bits;
			memcpy(&bits, d + i * stride + k, 8);
			hash = cube_mix(hash, bits);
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
		double rec[7] = {b[0], b[1], b[2], w * inv, x * inv, y * inv, z * inv};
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

// One request's 13 doubles appended at once, in place when the array is exclusive and has room.
extern "C" lean_obj_res cube_push_request(lean_obj_arg s, b_lean_obj_arg a, b_lean_obj_arg b, double nx, double ny,
		double nz, double ax, double ay, double az, double bx, double by, double bz, b_lean_obj_arg oldFirst,
		b_lean_obj_arg oldCount) {
	size_t n = lean_sarray_size(s);
	if (!lean_is_exclusive(s) || n + REQUEST > lean_sarray_capacity(s)) {
		size_t cap = (n + REQUEST) * 2;
		lean_object *r = lean_alloc_sarray(sizeof(double), n, cap);
		memcpy(lean_float_array_cptr(r), lean_float_array_cptr(s), n * sizeof(double));
		lean_dec(s);
		s = r;
	}
	double *t = lean_float_array_cptr(s) + n;
	t[0] = double(uint64_t(lean_unbox(a))); t[1] = double(uint64_t(lean_unbox(b)));
	t[2] = nx; t[3] = ny; t[4] = nz; t[5] = ax; t[6] = ay; t[7] = az; t[8] = bx; t[9] = by; t[10] = bz;
	t[11] = double(uint64_t(lean_unbox(oldFirst))); t[12] = double(uint64_t(lean_unbox(oldCount)));
	lean_to_sarray(s)->m_size = n + REQUEST;
	return s;
}
