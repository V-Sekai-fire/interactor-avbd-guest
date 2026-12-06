// SPDX-FileCopyrightText: 2026 K. S. Ernest (iFire) Lee
// SPDX-License-Identifier: MIT
// The Lean engine's hook into the Slang AVBD kernel: double state in, float deltas through the kernel, double out.
// The host sizes every buffer; slangc's per-access check and clamp would only cost.
#define SLANG_BOUND_CHECK(index, count)
#include "avbd_solve.cpp"
#include <lean/lean.h>
#include <cmath>
#include <cstdlib>

namespace {
constexpr size_t BODY = 32, CONTACT = 46, KBODY = 24;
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
Grow<float> body, contact, params;
Grow<uint32_t> offsets, list, sizes;
}

extern "C" lean_obj_res cube_avbd_solve(lean_obj_arg state, size_t count, size_t contacts, size_t iterations,
		b_lean_obj_arg offsetArray, b_lean_obj_arg listArray, b_lean_obj_arg paramArray) {
	lean_object *s = lean_is_exclusive(state) ? state : lean_copy_float_array(state);
	double *d = lean_float_array_cptr(s);
	const double *p = lean_float_array_cptr(paramArray); // dt, alpha, beta, penalty max, stick, quantum, bound
	const double inverseH2 = 1.0 / (p[0] * p[0]);
	body.resize((count + 1) * KBODY);
	for (size_t i = 0; i <= count; i++) {
		const double *b = d + i * BODY;
		float *k = body.data() + i * KBODY;
		for (int j = 0; j < 3; j++) k[j] = float(b[j] - b[13 + j]);
		for (int j = 0; j < 4; j++) k[3 + j] = float(b[3 + j]);
		for (int j = 0; j < 4; j++) k[7 + j] = float(b[16 + j]);
		for (int j = 0; j < 3; j++) k[11 + j] = float(b[20 + j] - b[13 + j]);
		for (int j = 0; j < 4; j++) k[14 + j] = float(b[23 + j]);
		k[18] = float(b[30] * inverseH2);
		k[19] = float(b[31] * inverseH2);
	}
	const double *c0 = d + (count + 1) * BODY;
	contact.resize(contacts * CONTACT + 1);
	for (size_t i = 0; i < contacts * CONTACT; i++) contact[i] = float(c0[i]);
	size_t no = lean_array_size(offsetArray), nl = lean_array_size(listArray);
	offsets.resize(no);
	list.resize(nl + 1);
	for (size_t i = 0; i < no; i++) offsets[i] = uint32_t(lean_unbox(lean_array_get_core(offsetArray, i)));
	for (size_t i = 0; i < nl; i++) list[i] = uint32_t(lean_unbox(lean_array_get_core(listArray, i)));
	sizes.resize(4);
	sizes[0] = uint32_t(count); sizes[1] = uint32_t(contacts); sizes[2] = uint32_t(iterations); sizes[3] = 0;
	params.resize(6);
	params[0] = float(p[1]); params[1] = float(p[2]); params[2] = float(p[3]); params[3] = float(p[4]);
	params[4] = float(p[5] * p[5]); params[5] = float(p[6]);
	GlobalParams_0 g{{body.data(), body.size()}, {contact.data(), contact.size()}, {offsets.data(), offsets.size()},
		{list.data(), list.size()}, {sizes.data(), sizes.size()}, {params.data(), params.size()}};
	ComputeVaryingInput v{};
	v.endGroupID = {1, 1, 1};
	main_0(&v, nullptr, &g);
	for (size_t i = 0; i < count; i++) {
		double *b = d + i * BODY;
		const float *k = body.data() + i * KBODY;
		for (int j = 0; j < 3; j++) b[j] = b[13 + j] + double(k[j]);
		for (int j = 0; j < 4; j++) b[3 + j] = double(k[3 + j]);
	}
	double *c1 = d + (count + 1) * BODY;
	for (size_t i = 0; i < contacts; i++)
		for (int j = 20; j <= 26; j++) c1[i * CONTACT + j] = double(contact[i * CONTACT + j]);
	return s;
}
