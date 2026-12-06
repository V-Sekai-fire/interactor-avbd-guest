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

// The first n doubles of a FloatArray, copied in one go (Lean's FloatArray has no extract).
extern "C" lean_obj_res cube_float_prefix(b_lean_obj_arg s, size_t n) {
	lean_object *r = lean_alloc_sarray(sizeof(double), n, n);
	memcpy(lean_float_array_cptr(r), lean_float_array_cptr(s), n * sizeof(double));
	return r;
}
