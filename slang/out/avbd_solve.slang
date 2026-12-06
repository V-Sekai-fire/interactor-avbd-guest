[[vk::binding(0, 0)]]
RWStructuredBuffer<float> body;
[[vk::binding(1, 0)]]
RWStructuredBuffer<float> contact;
[[vk::binding(2, 0)]]
StructuredBuffer<uint> offsets;
[[vk::binding(3, 0)]]
StructuredBuffer<uint> list;
[[vk::binding(4, 0)]]
RWStructuredBuffer<uint> sizes;
[[vk::binding(5, 0)]]
StructuredBuffer<float> params;

float3 quatDiff(float4 a, float4 b) {
  return float3((2.000000 * (((((-a.x) * b.y) + (a.y * b.x)) - (a.z * b.w)) + (a.w * b.z))), (2.000000 * (((((-a.x) * b.z) + (a.y * b.w)) + (a.z * b.x)) - (a.w * b.y))), (2.000000 * (((((-a.x) * b.w) - (a.y * b.z)) + (a.z * b.y)) + (a.w * b.x))));
}

float4 quatAdd(float4 q, float3 d) {
  float w = (q.x - (0.500000 * (((d.x * q.y) + (d.y * q.z)) + (d.z * q.w))));
  float x = (q.y + (0.500000 * (((d.x * q.x) + (d.y * q.w)) - (d.z * q.z))));
  float y = (q.z + (0.500000 * (((d.y * q.x) + (d.z * q.y)) - (d.x * q.w))));
  float z = (q.w + (0.500000 * (((d.z * q.x) + (d.x * q.z)) - (d.y * q.y))));
  float inv = (1.000000 / sqrt(((((w * w) + (x * x)) + (y * y)) + (z * z))));
  return float4((w * inv), (x * inv), (y * inv), (z * inv));
}

float3 evaluate(uint co, out float3 cv, out float scale, out float bound) {
  uint oa = (uint(contact[co]) * 24u);
  uint ob = (uint(contact[(co + 1u)]) * 24u);
  float3 dla = float3(body[oa], body[(oa + 1u)], body[(oa + 2u)]);
  float3 dlb = float3(body[ob], body[(ob + 1u)], body[(ob + 2u)]);
  float3 daa = float3(body[(oa + 20u)], body[((oa + 20u) + 1u)], body[((oa + 20u) + 2u)]);
  float3 dab = float3(body[(ob + 20u)], body[((ob + 20u) + 1u)], body[((ob + 20u) + 2u)]);
  float3 c0 = float3(contact[(co + 17u)], contact[((co + 17u) + 1u)], contact[((co + 17u) + 2u)]);
  cv = float3((((((c0.x * (1.000000 - params[0u])) + dot(float3(contact[(co + 2u)], contact[((co + 2u) + 1u)], contact[((co + 2u) + 2u)]), dla)) + dot(float3(contact[(co + 28u)], contact[((co + 28u) + 1u)], contact[((co + 28u) + 2u)]), daa)) - dot(float3(contact[(co + 2u)], contact[((co + 2u) + 1u)], contact[((co + 2u) + 2u)]), dlb)) - dot(float3(contact[(co + 37u)], contact[((co + 37u) + 1u)], contact[((co + 37u) + 2u)]), dab)), (((((c0.y * (1.000000 - params[0u])) + dot(float3(contact[(co + 5u)], contact[((co + 5u) + 1u)], contact[((co + 5u) + 2u)]), dla)) + dot(float3(contact[(co + 31u)], contact[((co + 31u) + 1u)], contact[((co + 31u) + 2u)]), daa)) - dot(float3(contact[(co + 5u)], contact[((co + 5u) + 1u)], contact[((co + 5u) + 2u)]), dlb)) - dot(float3(contact[(co + 40u)], contact[((co + 40u) + 1u)], contact[((co + 40u) + 2u)]), dab)), (((((c0.z * (1.000000 - params[0u])) + dot(float3(contact[(co + 8u)], contact[((co + 8u) + 1u)], contact[((co + 8u) + 2u)]), dla)) + dot(float3(contact[(co + 34u)], contact[((co + 34u) + 1u)], contact[((co + 34u) + 2u)]), daa)) - dot(float3(contact[(co + 8u)], contact[((co + 8u) + 1u)], contact[((co + 8u) + 2u)]), dlb)) - dot(float3(contact[(co + 43u)], contact[((co + 43u) + 1u)], contact[((co + 43u) + 2u)]), dab)));
  float3 k = float3(contact[(co + 20u)], contact[((co + 20u) + 1u)], contact[((co + 20u) + 2u)]);
  float3 l = float3(contact[(co + 23u)], contact[((co + 23u) + 1u)], contact[((co + 23u) + 2u)]);
  float fn = min(((k.x * cv.x) + l.x), 0.000000);
  float f1 = ((k.y * cv.y) + l.y);
  float f2 = ((k.z * cv.z) + l.z);
  bound = (abs(fn) * contact[(co + 27u)]);
  scale = sqrt(((f1 * f1) + (f2 * f2)));
  if (((scale > bound) && (scale > 0.000000))) {
    f1 = (f1 * (bound / scale));
    f2 = (f2 * (bound / scale));
  }
  return float3(fn, f1, f2);
}

[shader("compute")] [numthreads(1, 1, 1)]
void main(uint3 tid : SV_DispatchThreadID) {
  for (uint i = 0u; i < (sizes[0u] + 1u); ++i) {
    body[((i * 24u) + 20u)] = quatDiff(float4(body[((i * 24u) + 3u)], body[(((i * 24u) + 3u) + 1u)], body[(((i * 24u) + 3u) + 2u)], body[(((i * 24u) + 3u) + 3u)]), float4(body[((i * 24u) + 7u)], body[(((i * 24u) + 7u) + 1u)], body[(((i * 24u) + 7u) + 2u)], body[(((i * 24u) + 7u) + 3u)])).x;
    body[(((i * 24u) + 20u) + 1u)] = quatDiff(float4(body[((i * 24u) + 3u)], body[(((i * 24u) + 3u) + 1u)], body[(((i * 24u) + 3u) + 2u)], body[(((i * 24u) + 3u) + 3u)]), float4(body[((i * 24u) + 7u)], body[(((i * 24u) + 7u) + 1u)], body[(((i * 24u) + 7u) + 2u)], body[(((i * 24u) + 7u) + 3u)])).y;
    body[(((i * 24u) + 20u) + 2u)] = quatDiff(float4(body[((i * 24u) + 3u)], body[(((i * 24u) + 3u) + 1u)], body[(((i * 24u) + 3u) + 2u)], body[(((i * 24u) + 3u) + 3u)]), float4(body[((i * 24u) + 7u)], body[(((i * 24u) + 7u) + 1u)], body[(((i * 24u) + 7u) + 2u)], body[(((i * 24u) + 7u) + 3u)])).z;
  }
  uint it = 0u;
  uint moved = 1u;
  while (((it < sizes[2u]) && (moved == 1u))) {
    moved = 0u;
    for (uint i = 0u; i < sizes[0u]; ++i) {
      uint o = (i * 24u);
      float3 dl = float3(body[o], body[(o + 1u)], body[(o + 2u)]);
      float4 q = float4(body[(o + 3u)], body[((o + 3u) + 1u)], body[((o + 3u) + 2u)], body[((o + 3u) + 3u)]);
      float ml = body[(o + 18u)];
      float ma = body[(o + 19u)];
      float l00 = ml;
      float l10 = 0.000000;
      float l11 = ml;
      float l20 = 0.000000;
      float l21 = 0.000000;
      float l22 = ml;
      float a00 = ma;
      float a10 = 0.000000;
      float a11 = ma;
      float a20 = 0.000000;
      float a21 = 0.000000;
      float a22 = ma;
      float c00 = 0.000000;
      float c01 = 0.000000;
      float c02 = 0.000000;
      float c10 = 0.000000;
      float c11 = 0.000000;
      float c12 = 0.000000;
      float c20 = 0.000000;
      float c21 = 0.000000;
      float c22 = 0.000000;
      float3 bl = ((dl - float3(body[(o + 11u)], body[((o + 11u) + 1u)], body[((o + 11u) + 2u)])) * ml);
      float3 ba = (quatDiff(q, float4(body[(o + 14u)], body[((o + 14u) + 1u)], body[((o + 14u) + 2u)], body[((o + 14u) + 3u)])) * ma);
      for (uint k = offsets[i]; k < offsets[(i + 1u)]; ++k) {
        uint co = (list[k] * 46u);
        float3 cv = 0.000000;
        float scale = 0.000000;
        float bound = 0.000000;
        float3 fr = evaluate(co, cv, scale, bound);
        bool isA = (uint(contact[co]) == i);
        float sg = (isA ? 1.000000 : -1.000000);
        uint jo = (isA ? 28u : 37u);
        l00 = (l00 + (contact[(co + 20u)] * ((float3(contact[(co + 2u)], contact[((co + 2u) + 1u)], contact[((co + 2u) + 2u)]) * sg).x * (float3(contact[(co + 2u)], contact[((co + 2u) + 1u)], contact[((co + 2u) + 2u)]) * sg).x)));
        l10 = (l10 + (contact[(co + 20u)] * ((float3(contact[(co + 2u)], contact[((co + 2u) + 1u)], contact[((co + 2u) + 2u)]) * sg).y * (float3(contact[(co + 2u)], contact[((co + 2u) + 1u)], contact[((co + 2u) + 2u)]) * sg).x)));
        l11 = (l11 + (contact[(co + 20u)] * ((float3(contact[(co + 2u)], contact[((co + 2u) + 1u)], contact[((co + 2u) + 2u)]) * sg).y * (float3(contact[(co + 2u)], contact[((co + 2u) + 1u)], contact[((co + 2u) + 2u)]) * sg).y)));
        l20 = (l20 + (contact[(co + 20u)] * ((float3(contact[(co + 2u)], contact[((co + 2u) + 1u)], contact[((co + 2u) + 2u)]) * sg).z * (float3(contact[(co + 2u)], contact[((co + 2u) + 1u)], contact[((co + 2u) + 2u)]) * sg).x)));
        l21 = (l21 + (contact[(co + 20u)] * ((float3(contact[(co + 2u)], contact[((co + 2u) + 1u)], contact[((co + 2u) + 2u)]) * sg).z * (float3(contact[(co + 2u)], contact[((co + 2u) + 1u)], contact[((co + 2u) + 2u)]) * sg).y)));
        l22 = (l22 + (contact[(co + 20u)] * ((float3(contact[(co + 2u)], contact[((co + 2u) + 1u)], contact[((co + 2u) + 2u)]) * sg).z * (float3(contact[(co + 2u)], contact[((co + 2u) + 1u)], contact[((co + 2u) + 2u)]) * sg).z)));
        a00 = (a00 + (contact[(co + 20u)] * ((float3(contact[((co + jo) + 0u)], contact[(((co + jo) + 0u) + 1u)], contact[(((co + jo) + 0u) + 2u)]) * sg).x * (float3(contact[((co + jo) + 0u)], contact[(((co + jo) + 0u) + 1u)], contact[(((co + jo) + 0u) + 2u)]) * sg).x)));
        a10 = (a10 + (contact[(co + 20u)] * ((float3(contact[((co + jo) + 0u)], contact[(((co + jo) + 0u) + 1u)], contact[(((co + jo) + 0u) + 2u)]) * sg).y * (float3(contact[((co + jo) + 0u)], contact[(((co + jo) + 0u) + 1u)], contact[(((co + jo) + 0u) + 2u)]) * sg).x)));
        a11 = (a11 + (contact[(co + 20u)] * ((float3(contact[((co + jo) + 0u)], contact[(((co + jo) + 0u) + 1u)], contact[(((co + jo) + 0u) + 2u)]) * sg).y * (float3(contact[((co + jo) + 0u)], contact[(((co + jo) + 0u) + 1u)], contact[(((co + jo) + 0u) + 2u)]) * sg).y)));
        a20 = (a20 + (contact[(co + 20u)] * ((float3(contact[((co + jo) + 0u)], contact[(((co + jo) + 0u) + 1u)], contact[(((co + jo) + 0u) + 2u)]) * sg).z * (float3(contact[((co + jo) + 0u)], contact[(((co + jo) + 0u) + 1u)], contact[(((co + jo) + 0u) + 2u)]) * sg).x)));
        a21 = (a21 + (contact[(co + 20u)] * ((float3(contact[((co + jo) + 0u)], contact[(((co + jo) + 0u) + 1u)], contact[(((co + jo) + 0u) + 2u)]) * sg).z * (float3(contact[((co + jo) + 0u)], contact[(((co + jo) + 0u) + 1u)], contact[(((co + jo) + 0u) + 2u)]) * sg).y)));
        a22 = (a22 + (contact[(co + 20u)] * ((float3(contact[((co + jo) + 0u)], contact[(((co + jo) + 0u) + 1u)], contact[(((co + jo) + 0u) + 2u)]) * sg).z * (float3(contact[((co + jo) + 0u)], contact[(((co + jo) + 0u) + 1u)], contact[(((co + jo) + 0u) + 2u)]) * sg).z)));
        c00 = (c00 + (contact[(co + 20u)] * ((float3(contact[((co + jo) + 0u)], contact[(((co + jo) + 0u) + 1u)], contact[(((co + jo) + 0u) + 2u)]) * sg).x * (float3(contact[(co + 2u)], contact[((co + 2u) + 1u)], contact[((co + 2u) + 2u)]) * sg).x)));
        c01 = (c01 + (contact[(co + 20u)] * ((float3(contact[((co + jo) + 0u)], contact[(((co + jo) + 0u) + 1u)], contact[(((co + jo) + 0u) + 2u)]) * sg).x * (float3(contact[(co + 2u)], contact[((co + 2u) + 1u)], contact[((co + 2u) + 2u)]) * sg).y)));
        c02 = (c02 + (contact[(co + 20u)] * ((float3(contact[((co + jo) + 0u)], contact[(((co + jo) + 0u) + 1u)], contact[(((co + jo) + 0u) + 2u)]) * sg).x * (float3(contact[(co + 2u)], contact[((co + 2u) + 1u)], contact[((co + 2u) + 2u)]) * sg).z)));
        c10 = (c10 + (contact[(co + 20u)] * ((float3(contact[((co + jo) + 0u)], contact[(((co + jo) + 0u) + 1u)], contact[(((co + jo) + 0u) + 2u)]) * sg).y * (float3(contact[(co + 2u)], contact[((co + 2u) + 1u)], contact[((co + 2u) + 2u)]) * sg).x)));
        c11 = (c11 + (contact[(co + 20u)] * ((float3(contact[((co + jo) + 0u)], contact[(((co + jo) + 0u) + 1u)], contact[(((co + jo) + 0u) + 2u)]) * sg).y * (float3(contact[(co + 2u)], contact[((co + 2u) + 1u)], contact[((co + 2u) + 2u)]) * sg).y)));
        c12 = (c12 + (contact[(co + 20u)] * ((float3(contact[((co + jo) + 0u)], contact[(((co + jo) + 0u) + 1u)], contact[(((co + jo) + 0u) + 2u)]) * sg).y * (float3(contact[(co + 2u)], contact[((co + 2u) + 1u)], contact[((co + 2u) + 2u)]) * sg).z)));
        c20 = (c20 + (contact[(co + 20u)] * ((float3(contact[((co + jo) + 0u)], contact[(((co + jo) + 0u) + 1u)], contact[(((co + jo) + 0u) + 2u)]) * sg).z * (float3(contact[(co + 2u)], contact[((co + 2u) + 1u)], contact[((co + 2u) + 2u)]) * sg).x)));
        c21 = (c21 + (contact[(co + 20u)] * ((float3(contact[((co + jo) + 0u)], contact[(((co + jo) + 0u) + 1u)], contact[(((co + jo) + 0u) + 2u)]) * sg).z * (float3(contact[(co + 2u)], contact[((co + 2u) + 1u)], contact[((co + 2u) + 2u)]) * sg).y)));
        c22 = (c22 + (contact[(co + 20u)] * ((float3(contact[((co + jo) + 0u)], contact[(((co + jo) + 0u) + 1u)], contact[(((co + jo) + 0u) + 2u)]) * sg).z * (float3(contact[(co + 2u)], contact[((co + 2u) + 1u)], contact[((co + 2u) + 2u)]) * sg).z)));
        bl = (bl + ((float3(contact[(co + 2u)], contact[((co + 2u) + 1u)], contact[((co + 2u) + 2u)]) * sg) * fr.x));
        ba = (ba + ((float3(contact[((co + jo) + 0u)], contact[(((co + jo) + 0u) + 1u)], contact[(((co + jo) + 0u) + 2u)]) * sg) * fr.x));
        l00 = (l00 + (contact[(co + 21u)] * ((float3(contact[(co + 5u)], contact[((co + 5u) + 1u)], contact[((co + 5u) + 2u)]) * sg).x * (float3(contact[(co + 5u)], contact[((co + 5u) + 1u)], contact[((co + 5u) + 2u)]) * sg).x)));
        l10 = (l10 + (contact[(co + 21u)] * ((float3(contact[(co + 5u)], contact[((co + 5u) + 1u)], contact[((co + 5u) + 2u)]) * sg).y * (float3(contact[(co + 5u)], contact[((co + 5u) + 1u)], contact[((co + 5u) + 2u)]) * sg).x)));
        l11 = (l11 + (contact[(co + 21u)] * ((float3(contact[(co + 5u)], contact[((co + 5u) + 1u)], contact[((co + 5u) + 2u)]) * sg).y * (float3(contact[(co + 5u)], contact[((co + 5u) + 1u)], contact[((co + 5u) + 2u)]) * sg).y)));
        l20 = (l20 + (contact[(co + 21u)] * ((float3(contact[(co + 5u)], contact[((co + 5u) + 1u)], contact[((co + 5u) + 2u)]) * sg).z * (float3(contact[(co + 5u)], contact[((co + 5u) + 1u)], contact[((co + 5u) + 2u)]) * sg).x)));
        l21 = (l21 + (contact[(co + 21u)] * ((float3(contact[(co + 5u)], contact[((co + 5u) + 1u)], contact[((co + 5u) + 2u)]) * sg).z * (float3(contact[(co + 5u)], contact[((co + 5u) + 1u)], contact[((co + 5u) + 2u)]) * sg).y)));
        l22 = (l22 + (contact[(co + 21u)] * ((float3(contact[(co + 5u)], contact[((co + 5u) + 1u)], contact[((co + 5u) + 2u)]) * sg).z * (float3(contact[(co + 5u)], contact[((co + 5u) + 1u)], contact[((co + 5u) + 2u)]) * sg).z)));
        a00 = (a00 + (contact[(co + 21u)] * ((float3(contact[((co + jo) + 3u)], contact[(((co + jo) + 3u) + 1u)], contact[(((co + jo) + 3u) + 2u)]) * sg).x * (float3(contact[((co + jo) + 3u)], contact[(((co + jo) + 3u) + 1u)], contact[(((co + jo) + 3u) + 2u)]) * sg).x)));
        a10 = (a10 + (contact[(co + 21u)] * ((float3(contact[((co + jo) + 3u)], contact[(((co + jo) + 3u) + 1u)], contact[(((co + jo) + 3u) + 2u)]) * sg).y * (float3(contact[((co + jo) + 3u)], contact[(((co + jo) + 3u) + 1u)], contact[(((co + jo) + 3u) + 2u)]) * sg).x)));
        a11 = (a11 + (contact[(co + 21u)] * ((float3(contact[((co + jo) + 3u)], contact[(((co + jo) + 3u) + 1u)], contact[(((co + jo) + 3u) + 2u)]) * sg).y * (float3(contact[((co + jo) + 3u)], contact[(((co + jo) + 3u) + 1u)], contact[(((co + jo) + 3u) + 2u)]) * sg).y)));
        a20 = (a20 + (contact[(co + 21u)] * ((float3(contact[((co + jo) + 3u)], contact[(((co + jo) + 3u) + 1u)], contact[(((co + jo) + 3u) + 2u)]) * sg).z * (float3(contact[((co + jo) + 3u)], contact[(((co + jo) + 3u) + 1u)], contact[(((co + jo) + 3u) + 2u)]) * sg).x)));
        a21 = (a21 + (contact[(co + 21u)] * ((float3(contact[((co + jo) + 3u)], contact[(((co + jo) + 3u) + 1u)], contact[(((co + jo) + 3u) + 2u)]) * sg).z * (float3(contact[((co + jo) + 3u)], contact[(((co + jo) + 3u) + 1u)], contact[(((co + jo) + 3u) + 2u)]) * sg).y)));
        a22 = (a22 + (contact[(co + 21u)] * ((float3(contact[((co + jo) + 3u)], contact[(((co + jo) + 3u) + 1u)], contact[(((co + jo) + 3u) + 2u)]) * sg).z * (float3(contact[((co + jo) + 3u)], contact[(((co + jo) + 3u) + 1u)], contact[(((co + jo) + 3u) + 2u)]) * sg).z)));
        c00 = (c00 + (contact[(co + 21u)] * ((float3(contact[((co + jo) + 3u)], contact[(((co + jo) + 3u) + 1u)], contact[(((co + jo) + 3u) + 2u)]) * sg).x * (float3(contact[(co + 5u)], contact[((co + 5u) + 1u)], contact[((co + 5u) + 2u)]) * sg).x)));
        c01 = (c01 + (contact[(co + 21u)] * ((float3(contact[((co + jo) + 3u)], contact[(((co + jo) + 3u) + 1u)], contact[(((co + jo) + 3u) + 2u)]) * sg).x * (float3(contact[(co + 5u)], contact[((co + 5u) + 1u)], contact[((co + 5u) + 2u)]) * sg).y)));
        c02 = (c02 + (contact[(co + 21u)] * ((float3(contact[((co + jo) + 3u)], contact[(((co + jo) + 3u) + 1u)], contact[(((co + jo) + 3u) + 2u)]) * sg).x * (float3(contact[(co + 5u)], contact[((co + 5u) + 1u)], contact[((co + 5u) + 2u)]) * sg).z)));
        c10 = (c10 + (contact[(co + 21u)] * ((float3(contact[((co + jo) + 3u)], contact[(((co + jo) + 3u) + 1u)], contact[(((co + jo) + 3u) + 2u)]) * sg).y * (float3(contact[(co + 5u)], contact[((co + 5u) + 1u)], contact[((co + 5u) + 2u)]) * sg).x)));
        c11 = (c11 + (contact[(co + 21u)] * ((float3(contact[((co + jo) + 3u)], contact[(((co + jo) + 3u) + 1u)], contact[(((co + jo) + 3u) + 2u)]) * sg).y * (float3(contact[(co + 5u)], contact[((co + 5u) + 1u)], contact[((co + 5u) + 2u)]) * sg).y)));
        c12 = (c12 + (contact[(co + 21u)] * ((float3(contact[((co + jo) + 3u)], contact[(((co + jo) + 3u) + 1u)], contact[(((co + jo) + 3u) + 2u)]) * sg).y * (float3(contact[(co + 5u)], contact[((co + 5u) + 1u)], contact[((co + 5u) + 2u)]) * sg).z)));
        c20 = (c20 + (contact[(co + 21u)] * ((float3(contact[((co + jo) + 3u)], contact[(((co + jo) + 3u) + 1u)], contact[(((co + jo) + 3u) + 2u)]) * sg).z * (float3(contact[(co + 5u)], contact[((co + 5u) + 1u)], contact[((co + 5u) + 2u)]) * sg).x)));
        c21 = (c21 + (contact[(co + 21u)] * ((float3(contact[((co + jo) + 3u)], contact[(((co + jo) + 3u) + 1u)], contact[(((co + jo) + 3u) + 2u)]) * sg).z * (float3(contact[(co + 5u)], contact[((co + 5u) + 1u)], contact[((co + 5u) + 2u)]) * sg).y)));
        c22 = (c22 + (contact[(co + 21u)] * ((float3(contact[((co + jo) + 3u)], contact[(((co + jo) + 3u) + 1u)], contact[(((co + jo) + 3u) + 2u)]) * sg).z * (float3(contact[(co + 5u)], contact[((co + 5u) + 1u)], contact[((co + 5u) + 2u)]) * sg).z)));
        bl = (bl + ((float3(contact[(co + 5u)], contact[((co + 5u) + 1u)], contact[((co + 5u) + 2u)]) * sg) * fr.y));
        ba = (ba + ((float3(contact[((co + jo) + 3u)], contact[(((co + jo) + 3u) + 1u)], contact[(((co + jo) + 3u) + 2u)]) * sg) * fr.y));
        l00 = (l00 + (contact[(co + 22u)] * ((float3(contact[(co + 8u)], contact[((co + 8u) + 1u)], contact[((co + 8u) + 2u)]) * sg).x * (float3(contact[(co + 8u)], contact[((co + 8u) + 1u)], contact[((co + 8u) + 2u)]) * sg).x)));
        l10 = (l10 + (contact[(co + 22u)] * ((float3(contact[(co + 8u)], contact[((co + 8u) + 1u)], contact[((co + 8u) + 2u)]) * sg).y * (float3(contact[(co + 8u)], contact[((co + 8u) + 1u)], contact[((co + 8u) + 2u)]) * sg).x)));
        l11 = (l11 + (contact[(co + 22u)] * ((float3(contact[(co + 8u)], contact[((co + 8u) + 1u)], contact[((co + 8u) + 2u)]) * sg).y * (float3(contact[(co + 8u)], contact[((co + 8u) + 1u)], contact[((co + 8u) + 2u)]) * sg).y)));
        l20 = (l20 + (contact[(co + 22u)] * ((float3(contact[(co + 8u)], contact[((co + 8u) + 1u)], contact[((co + 8u) + 2u)]) * sg).z * (float3(contact[(co + 8u)], contact[((co + 8u) + 1u)], contact[((co + 8u) + 2u)]) * sg).x)));
        l21 = (l21 + (contact[(co + 22u)] * ((float3(contact[(co + 8u)], contact[((co + 8u) + 1u)], contact[((co + 8u) + 2u)]) * sg).z * (float3(contact[(co + 8u)], contact[((co + 8u) + 1u)], contact[((co + 8u) + 2u)]) * sg).y)));
        l22 = (l22 + (contact[(co + 22u)] * ((float3(contact[(co + 8u)], contact[((co + 8u) + 1u)], contact[((co + 8u) + 2u)]) * sg).z * (float3(contact[(co + 8u)], contact[((co + 8u) + 1u)], contact[((co + 8u) + 2u)]) * sg).z)));
        a00 = (a00 + (contact[(co + 22u)] * ((float3(contact[((co + jo) + 6u)], contact[(((co + jo) + 6u) + 1u)], contact[(((co + jo) + 6u) + 2u)]) * sg).x * (float3(contact[((co + jo) + 6u)], contact[(((co + jo) + 6u) + 1u)], contact[(((co + jo) + 6u) + 2u)]) * sg).x)));
        a10 = (a10 + (contact[(co + 22u)] * ((float3(contact[((co + jo) + 6u)], contact[(((co + jo) + 6u) + 1u)], contact[(((co + jo) + 6u) + 2u)]) * sg).y * (float3(contact[((co + jo) + 6u)], contact[(((co + jo) + 6u) + 1u)], contact[(((co + jo) + 6u) + 2u)]) * sg).x)));
        a11 = (a11 + (contact[(co + 22u)] * ((float3(contact[((co + jo) + 6u)], contact[(((co + jo) + 6u) + 1u)], contact[(((co + jo) + 6u) + 2u)]) * sg).y * (float3(contact[((co + jo) + 6u)], contact[(((co + jo) + 6u) + 1u)], contact[(((co + jo) + 6u) + 2u)]) * sg).y)));
        a20 = (a20 + (contact[(co + 22u)] * ((float3(contact[((co + jo) + 6u)], contact[(((co + jo) + 6u) + 1u)], contact[(((co + jo) + 6u) + 2u)]) * sg).z * (float3(contact[((co + jo) + 6u)], contact[(((co + jo) + 6u) + 1u)], contact[(((co + jo) + 6u) + 2u)]) * sg).x)));
        a21 = (a21 + (contact[(co + 22u)] * ((float3(contact[((co + jo) + 6u)], contact[(((co + jo) + 6u) + 1u)], contact[(((co + jo) + 6u) + 2u)]) * sg).z * (float3(contact[((co + jo) + 6u)], contact[(((co + jo) + 6u) + 1u)], contact[(((co + jo) + 6u) + 2u)]) * sg).y)));
        a22 = (a22 + (contact[(co + 22u)] * ((float3(contact[((co + jo) + 6u)], contact[(((co + jo) + 6u) + 1u)], contact[(((co + jo) + 6u) + 2u)]) * sg).z * (float3(contact[((co + jo) + 6u)], contact[(((co + jo) + 6u) + 1u)], contact[(((co + jo) + 6u) + 2u)]) * sg).z)));
        c00 = (c00 + (contact[(co + 22u)] * ((float3(contact[((co + jo) + 6u)], contact[(((co + jo) + 6u) + 1u)], contact[(((co + jo) + 6u) + 2u)]) * sg).x * (float3(contact[(co + 8u)], contact[((co + 8u) + 1u)], contact[((co + 8u) + 2u)]) * sg).x)));
        c01 = (c01 + (contact[(co + 22u)] * ((float3(contact[((co + jo) + 6u)], contact[(((co + jo) + 6u) + 1u)], contact[(((co + jo) + 6u) + 2u)]) * sg).x * (float3(contact[(co + 8u)], contact[((co + 8u) + 1u)], contact[((co + 8u) + 2u)]) * sg).y)));
        c02 = (c02 + (contact[(co + 22u)] * ((float3(contact[((co + jo) + 6u)], contact[(((co + jo) + 6u) + 1u)], contact[(((co + jo) + 6u) + 2u)]) * sg).x * (float3(contact[(co + 8u)], contact[((co + 8u) + 1u)], contact[((co + 8u) + 2u)]) * sg).z)));
        c10 = (c10 + (contact[(co + 22u)] * ((float3(contact[((co + jo) + 6u)], contact[(((co + jo) + 6u) + 1u)], contact[(((co + jo) + 6u) + 2u)]) * sg).y * (float3(contact[(co + 8u)], contact[((co + 8u) + 1u)], contact[((co + 8u) + 2u)]) * sg).x)));
        c11 = (c11 + (contact[(co + 22u)] * ((float3(contact[((co + jo) + 6u)], contact[(((co + jo) + 6u) + 1u)], contact[(((co + jo) + 6u) + 2u)]) * sg).y * (float3(contact[(co + 8u)], contact[((co + 8u) + 1u)], contact[((co + 8u) + 2u)]) * sg).y)));
        c12 = (c12 + (contact[(co + 22u)] * ((float3(contact[((co + jo) + 6u)], contact[(((co + jo) + 6u) + 1u)], contact[(((co + jo) + 6u) + 2u)]) * sg).y * (float3(contact[(co + 8u)], contact[((co + 8u) + 1u)], contact[((co + 8u) + 2u)]) * sg).z)));
        c20 = (c20 + (contact[(co + 22u)] * ((float3(contact[((co + jo) + 6u)], contact[(((co + jo) + 6u) + 1u)], contact[(((co + jo) + 6u) + 2u)]) * sg).z * (float3(contact[(co + 8u)], contact[((co + 8u) + 1u)], contact[((co + 8u) + 2u)]) * sg).x)));
        c21 = (c21 + (contact[(co + 22u)] * ((float3(contact[((co + jo) + 6u)], contact[(((co + jo) + 6u) + 1u)], contact[(((co + jo) + 6u) + 2u)]) * sg).z * (float3(contact[(co + 8u)], contact[((co + 8u) + 1u)], contact[((co + 8u) + 2u)]) * sg).y)));
        c22 = (c22 + (contact[(co + 22u)] * ((float3(contact[((co + jo) + 6u)], contact[(((co + jo) + 6u) + 1u)], contact[(((co + jo) + 6u) + 2u)]) * sg).z * (float3(contact[(co + 8u)], contact[((co + 8u) + 1u)], contact[((co + 8u) + 2u)]) * sg).z)));
        bl = (bl + ((float3(contact[(co + 8u)], contact[((co + 8u) + 1u)], contact[((co + 8u) + 2u)]) * sg) * fr.z));
        ba = (ba + ((float3(contact[((co + jo) + 6u)], contact[(((co + jo) + 6u) + 1u)], contact[(((co + jo) + 6u) + 2u)]) * sg) * fr.z));
      }
      float L21 = (l10 / l00);
      float L31 = (l20 / l00);
      float L41 = (c00 / l00);
      float L51 = (c10 / l00);
      float L61 = (c20 / l00);
      float D1 = l00;
      float D2 = (l11 - ((L21 * L21) * D1));
      float L32 = ((l21 - ((L21 * L31) * D1)) / D2);
      float L42 = ((c01 - ((L21 * L41) * D1)) / D2);
      float L52 = ((c11 - ((L21 * L51) * D1)) / D2);
      float L62 = ((c21 - ((L21 * L61) * D1)) / D2);
      float D3 = (l22 - (((L31 * L31) * D1) + ((L32 * L32) * D2)));
      float L43 = (((c02 - ((L31 * L41) * D1)) - ((L32 * L42) * D2)) / D3);
      float L53 = (((c12 - ((L31 * L51) * D1)) - ((L32 * L52) * D2)) / D3);
      float L63 = (((c22 - ((L31 * L61) * D1)) - ((L32 * L62) * D2)) / D3);
      float D4 = (a00 - ((((L41 * L41) * D1) + ((L42 * L42) * D2)) + ((L43 * L43) * D3)));
      float L54 = ((((a10 - ((L41 * L51) * D1)) - ((L42 * L52) * D2)) - ((L43 * L53) * D3)) / D4);
      float L64 = ((((a20 - ((L41 * L61) * D1)) - ((L42 * L62) * D2)) - ((L43 * L63) * D3)) / D4);
      float D5 = (a11 - (((((L51 * L51) * D1) + ((L52 * L52) * D2)) + ((L53 * L53) * D3)) + ((L54 * L54) * D4)));
      float L65 = (((((a21 - ((L51 * L61) * D1)) - ((L52 * L62) * D2)) - ((L53 * L63) * D3)) - ((L54 * L64) * D4)) / D5);
      float D6 = (a22 - ((((((L61 * L61) * D1) + ((L62 * L62) * D2)) + ((L63 * L63) * D3)) + ((L64 * L64) * D4)) + ((L65 * L65) * D5)));
      float y1 = (-bl.x);
      float y2 = ((-bl.y) - (L21 * y1));
      float y3 = (((-bl.z) - (L31 * y1)) - (L32 * y2));
      float y4 = ((((-ba.x) - (L41 * y1)) - (L42 * y2)) - (L43 * y3));
      float y5 = (((((-ba.y) - (L51 * y1)) - (L52 * y2)) - (L53 * y3)) - (L54 * y4));
      float y6 = ((((((-ba.z) - (L61 * y1)) - (L62 * y2)) - (L63 * y3)) - (L64 * y4)) - (L65 * y5));
      float xa2 = (y6 / D6);
      float xa1 = ((y5 / D5) - (L65 * xa2));
      float xa0 = (((y4 / D4) - (L54 * xa1)) - (L64 * xa2));
      float xl2 = ((((y3 / D3) - (L43 * xa0)) - (L53 * xa1)) - (L63 * xa2));
      float xl1 = (((((y2 / D2) - (L32 * xl2)) - (L42 * xa0)) - (L52 * xa1)) - (L62 * xa2));
      float xl0 = ((((((y1 / D1) - (L21 * xl1)) - (L31 * xl2)) - (L41 * xa0)) - (L51 * xa1)) - (L61 * xa2));
      float3 xl = float3(xl0, xl1, xl2);
      float3 xa = float3(xa0, xa1, xa2);
      body[o] = (dl + xl).x;
      body[(o + 1u)] = (dl + xl).y;
      body[(o + 2u)] = (dl + xl).z;
      float4 qn = quatAdd(q, xa);
      body[(o + 3u)] = qn.x;
      body[((o + 3u) + 1u)] = qn.y;
      body[((o + 3u) + 2u)] = qn.z;
      body[((o + 3u) + 3u)] = qn.w;
      body[(o + 20u)] = quatDiff(qn, float4(body[(o + 7u)], body[((o + 7u) + 1u)], body[((o + 7u) + 2u)], body[((o + 7u) + 3u)])).x;
      body[((o + 20u) + 1u)] = quatDiff(qn, float4(body[(o + 7u)], body[((o + 7u) + 1u)], body[((o + 7u) + 2u)], body[((o + 7u) + 3u)])).y;
      body[((o + 20u) + 2u)] = quatDiff(qn, float4(body[(o + 7u)], body[((o + 7u) + 1u)], body[((o + 7u) + 2u)], body[((o + 7u) + 3u)])).z;
      if (((dot(xl, xl) >= params[4u]) || (((dot(xa, xa) * params[5u]) * params[5u]) >= params[4u]))) {
        moved = 1u;
      }
    }
    for (uint c = 0u; c < sizes[1u]; ++c) {
      uint co = (c * 46u);
      float3 cv = 0.000000;
      float scale = 0.000000;
      float bound = 0.000000;
      float3 fr = evaluate(co, cv, scale, bound);
      contact[(co + 23u)] = fr.x;
      contact[((co + 23u) + 1u)] = fr.y;
      contact[((co + 23u) + 2u)] = fr.z;
      if ((fr.x < 0.000000)) {
        contact[(co + 20u)] = min((contact[(co + 20u)] + (params[1u] * abs(cv.x))), params[2u]);
      }
      if ((scale <= bound)) {
        contact[(co + 21u)] = min((contact[(co + 21u)] + (params[1u] * abs(cv.y))), params[2u]);
        contact[(co + 22u)] = min((contact[(co + 22u)] + (params[1u] * abs(cv.z))), params[2u]);
        contact[(co + 26u)] = ((sqrt(((cv.y * cv.y) + (cv.z * cv.z))) < params[3u]) ? 1.000000 : 0.000000);
      }
    }
    it = (it + 1u);
  }
  sizes[3u] = it;
}
