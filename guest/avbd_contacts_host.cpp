// SPDX-FileCopyrightText: 2026 K. S. Ernest (iFire) Lee
// SPDX-License-Identifier: MIT
// The Lean engine's hook into the Slang contact-build kernel. Lean queues 13-float requests after the body
// region (a, b, normal a->b, xA, xB, first and count of the old contacts to match); this replaces them with
// 46-float contact records.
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
Grow<float> request, rotation, old, out, params;
Grow<int32_t> range, sizes;
}

extern "C" lean_obj_res cube_build_contacts(lean_obj_arg state, b_lean_obj_arg oldState, size_t count, size_t oldContacts,
		size_t requests, b_lean_obj_arg paramArray) {
	const double *d = lean_float_array_cptr(state);
	const size_t bodyEnd = (count + 1) * BODY;
	request.resize(requests * KREQUEST + 1);
	range.resize(requests * 2 + 1);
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
	const double *o = lean_float_array_cptr(oldState) + bodyEnd;
	old.resize(oldContacts * CONTACT + 1);
	// The match reads only the anchors (11-16) and the warm start (20-26) of an old contact.
	for (size_t c = 0; c < oldContacts; c++)
		for (size_t j = 11; j <= 26; j++) old.ptr[c * CONTACT + j] = float(o[c * CONTACT + j]);
	out.resize(requests * CONTACT + 1);
	sizes.resize(1);
	sizes.ptr[0] = int32_t(requests);
	const double *p = lean_float_array_cptr(paramArray);
	params.resize(7);
	for (int j = 0; j < 7; j++) params.ptr[j] = float(p[j]);
	ContactsGlobalParams_0 g{{request.ptr, request.n}, {range.ptr, range.n},
		{reinterpret_cast<Vector<float, 4> *>(rotation.ptr), count + 1}, {old.ptr, old.n}, {out.ptr, out.n},
		{sizes.ptr, sizes.n}, {params.ptr, params.n}};
	ComputeVaryingInput v{};
	v.endGroupID = {1, 1, 1};
	contacts_main_0(&v, nullptr, &g);
	lean_object *s = lean_alloc_sarray(sizeof(double), bodyEnd + requests * CONTACT, bodyEnd + requests * CONTACT);
	double *t = lean_float_array_cptr(s);
	for (size_t i = 0; i < bodyEnd; i++) t[i] = d[i];
	for (size_t i = 0; i < requests * CONTACT; i++) t[bodyEnd + i] = double(out.ptr[i]);
	lean_dec(state);
	return s;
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
