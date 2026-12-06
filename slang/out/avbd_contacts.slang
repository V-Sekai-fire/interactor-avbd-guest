[[vk::binding(0, 0)]]
StructuredBuffer<float> request;
[[vk::binding(1, 0)]]
StructuredBuffer<uint> oldRange;
[[vk::binding(2, 0)]]
StructuredBuffer<float4> rotation;
[[vk::binding(3, 0)]]
StructuredBuffer<float> old;
[[vk::binding(4, 0)]]
RWStructuredBuffer<float> out;
[[vk::binding(5, 0)]]
StructuredBuffer<uint> sizes;
[[vk::binding(6, 0)]]
StructuredBuffer<float> params;

float3 rotate(float4 q, float3 p) {
  float3 uq = float3(q.y, q.z, q.w);
  float3 tq = (cross(uq, p) * 2.000000);
  return ((p + (tq * q.x)) + cross(uq, tq));
}

float3 rotateInverse(float4 q, float3 p) {
  float3 uq = (-float3(q.y, q.z, q.w));
  float3 tq = (cross(uq, p) * 2.000000);
  return ((p + (tq * q.x)) + cross(uq, tq));
}

[shader("compute")] [numthreads(1, 1, 1)]
void main(uint3 tid : SV_DispatchThreadID) {
  for (uint r = 0u; r < sizes[0u]; ++r) {
    uint ro = (r * 16u);
    uint a = uint(request[ro]);
    uint b = uint(request[(ro + 1u)]);
    float3 n = float3(request[(ro + 2u)], request[((ro + 2u) + 1u)], request[((ro + 2u) + 2u)]);
    float4 qa = rotation[a];
    float4 qb = rotation[b];
    float3 rA = rotateInverse(qa, float3(request[(ro + 5u)], request[((ro + 5u) + 1u)], request[((ro + 5u) + 2u)]));
    float3 rB = rotateInverse(qb, float3(request[(ro + 8u)], request[((ro + 8u) + 1u)], request[((ro + 8u) + 2u)]));
    float3 pen = 0.000000;
    float3 lam = 0.000000;
    float stick = 0.000000;
    float3 bAnchor = rB;
    uint found = 0u;
    uint o = 0u;
    for (uint k = 0u; k < oldRange[((r * 2u) + 1u)]; ++k) {
      o = ((oldRange[(r * 2u)] + k) * 46u);
      float3 dd = (float3(old[(o + 14u)], old[(o + 15u)], old[(o + 16u)]) - bAnchor);
      if ((dot(dd, dd) < params[6u])) {
        found = (o + 1u);
        if ((old[(o + 26u)] > 0.500000)) {
          bAnchor = float3(old[(o + 14u)], old[(o + 15u)], old[(o + 16u)]);
        }
      }
    }
    if ((found > 0u)) {
      o = (found - 1u);
      stick = old[(o + 26u)];
      pen = float3(old[(o + 20u)], old[(o + 21u)], old[(o + 22u)]);
      lam = float3(old[(o + 23u)], old[(o + 24u)], old[(o + 25u)]);
      if ((stick > 0.500000)) {
        rA = float3(old[(o + 11u)], old[(o + 12u)], old[(o + 13u)]);
        rB = float3(old[(o + 14u)], old[(o + 15u)], old[(o + 16u)]);
      }
    }
    float3 t1 = ((abs(n.x) > abs(n.z)) ? float3((-n.y), n.x, 0.000000) : float3(0.000000, (-n.z), n.y));
    t1 = (t1 * (1.000000 / sqrt(dot(t1, t1))));
    float3 t2 = cross(n, t1);
    float3 rAw = rotate(qa, rA);
    float3 rBw = rotate(qb, rB);
    float3 d = ((float3(request[(ro + 11u)], request[((ro + 11u) + 1u)], request[((ro + 11u) + 2u)]) + rAw) - rBw);
    uint w = (r * 46u);
    out[w] = float(a);
    out[(w + 1u)] = float(b);
    out[(w + 2u)] = n.x;
    out[((w + 2u) + 1u)] = n.y;
    out[((w + 2u) + 2u)] = n.z;
    out[(w + 5u)] = t1.x;
    out[((w + 5u) + 1u)] = t1.y;
    out[((w + 5u) + 2u)] = t1.z;
    out[(w + 8u)] = t2.x;
    out[((w + 8u) + 1u)] = t2.y;
    out[((w + 8u) + 2u)] = t2.z;
    out[(w + 11u)] = rA.x;
    out[((w + 11u) + 1u)] = rA.y;
    out[((w + 11u) + 2u)] = rA.z;
    out[(w + 14u)] = rB.x;
    out[((w + 14u) + 1u)] = rB.y;
    out[((w + 14u) + 2u)] = rB.z;
    out[(w + 17u)] = float3((dot(n, d) + params[0u]), dot(t1, d), dot(t2, d)).x;
    out[((w + 17u) + 1u)] = float3((dot(n, d) + params[0u]), dot(t1, d), dot(t2, d)).y;
    out[((w + 17u) + 2u)] = float3((dot(n, d) + params[0u]), dot(t1, d), dot(t2, d)).z;
    out[(w + 20u)] = float3(max(params[1u], min(params[2u], (pen.x * params[4u]))), max(params[1u], min(params[2u], (pen.y * params[4u]))), max(params[1u], min(params[2u], (pen.z * params[4u])))).x;
    out[((w + 20u) + 1u)] = float3(max(params[1u], min(params[2u], (pen.x * params[4u]))), max(params[1u], min(params[2u], (pen.y * params[4u]))), max(params[1u], min(params[2u], (pen.z * params[4u])))).y;
    out[((w + 20u) + 2u)] = float3(max(params[1u], min(params[2u], (pen.x * params[4u]))), max(params[1u], min(params[2u], (pen.y * params[4u]))), max(params[1u], min(params[2u], (pen.z * params[4u])))).z;
    out[(w + 23u)] = (lam * (params[3u] * params[4u])).x;
    out[((w + 23u) + 1u)] = (lam * (params[3u] * params[4u])).y;
    out[((w + 23u) + 2u)] = (lam * (params[3u] * params[4u])).z;
    out[(w + 26u)] = stick;
    out[(w + 27u)] = params[5u];
    out[(w + 28u)] = cross(rAw, n).x;
    out[((w + 28u) + 1u)] = cross(rAw, n).y;
    out[((w + 28u) + 2u)] = cross(rAw, n).z;
    out[(w + 31u)] = cross(rAw, t1).x;
    out[((w + 31u) + 1u)] = cross(rAw, t1).y;
    out[((w + 31u) + 2u)] = cross(rAw, t1).z;
    out[(w + 34u)] = cross(rAw, t2).x;
    out[((w + 34u) + 1u)] = cross(rAw, t2).y;
    out[((w + 34u) + 2u)] = cross(rAw, t2).z;
    out[(w + 37u)] = cross(rBw, n).x;
    out[((w + 37u) + 1u)] = cross(rBw, n).y;
    out[((w + 37u) + 2u)] = cross(rBw, n).z;
    out[(w + 40u)] = cross(rBw, t1).x;
    out[((w + 40u) + 1u)] = cross(rBw, t1).y;
    out[((w + 40u) + 2u)] = cross(rBw, t1).z;
    out[(w + 43u)] = cross(rBw, t2).x;
    out[((w + 43u) + 1u)] = cross(rBw, t2).y;
    out[((w + 43u) + 2u)] = cross(rBw, t2).z;
  }
}
