[[vk::binding(0, 0)]]
StructuredBuffer<float> request;
[[vk::binding(1, 0)]]
StructuredBuffer<int> oldRange;
[[vk::binding(2, 0)]]
StructuredBuffer<float4> rotation;
[[vk::binding(3, 0)]]
StructuredBuffer<float> old;
[[vk::binding(4, 0)]]
RWStructuredBuffer<float> out;
[[vk::binding(5, 0)]]
StructuredBuffer<int> sizes;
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
  for (uint r = 0; r < int(sizes[0]); ++r) {
    int ro = (r * 16);
    int a = int(request[ro]);
    int b = int(request[(ro + 1)]);
    float3 n = float3(request[(ro + 2)], request[((ro + 2) + 1)], request[((ro + 2) + 2)]);
    float4 qa = rotation[a];
    float4 qb = rotation[b];
    float3 rA = rotateInverse(qa, float3(request[(ro + 5)], request[((ro + 5) + 1)], request[((ro + 5) + 2)]));
    float3 rB = rotateInverse(qb, float3(request[(ro + 8)], request[((ro + 8) + 1)], request[((ro + 8) + 2)]));
    float3 pen = 0.000000;
    float3 lam = 0.000000;
    float stick = 0.000000;
    float3 bAnchor = rB;
    int found = 0;
    int o = 0;
    for (uint k = 0; k < int(oldRange[((r * 2) + 1)]); ++k) {
      o = ((int(oldRange[(r * 2)]) + k) * 46);
      float3 dd = (float3(old[(o + 14)], old[(o + 15)], old[(o + 16)]) - bAnchor);
      if ((dot(dd, dd) < params[6])) {
        found = (o + 1);
        if ((old[(o + 26)] > 0.500000)) {
          bAnchor = float3(old[(o + 14)], old[(o + 15)], old[(o + 16)]);
        }
      }
    }
    if ((found > 0)) {
      o = (found - 1);
      stick = old[(o + 26)];
      pen = float3(old[(o + 20)], old[(o + 21)], old[(o + 22)]);
      lam = float3(old[(o + 23)], old[(o + 24)], old[(o + 25)]);
      if ((stick > 0.500000)) {
        rA = float3(old[(o + 11)], old[(o + 12)], old[(o + 13)]);
        rB = float3(old[(o + 14)], old[(o + 15)], old[(o + 16)]);
      }
    }
    float3 t1 = ((abs(n.x) > abs(n.z)) ? float3((-n.y), n.x, 0.000000) : float3(0.000000, (-n.z), n.y));
    t1 = (t1 * (1.000000 / sqrt(dot(t1, t1))));
    float3 t2 = cross(n, t1);
    float3 rAw = rotate(qa, rA);
    float3 rBw = rotate(qb, rB);
    float3 d = ((float3(request[(ro + 11)], request[((ro + 11) + 1)], request[((ro + 11) + 2)]) + rAw) - rBw);
    int w = (r * 46);
    out[w] = float(a);
    out[(w + 1)] = float(b);
    out[(w + 2)] = n.x;
    out[((w + 2) + 1)] = n.y;
    out[((w + 2) + 2)] = n.z;
    out[(w + 5)] = t1.x;
    out[((w + 5) + 1)] = t1.y;
    out[((w + 5) + 2)] = t1.z;
    out[(w + 8)] = t2.x;
    out[((w + 8) + 1)] = t2.y;
    out[((w + 8) + 2)] = t2.z;
    out[(w + 11)] = rA.x;
    out[((w + 11) + 1)] = rA.y;
    out[((w + 11) + 2)] = rA.z;
    out[(w + 14)] = rB.x;
    out[((w + 14) + 1)] = rB.y;
    out[((w + 14) + 2)] = rB.z;
    out[(w + 17)] = float3((dot(n, d) + params[0]), dot(t1, d), dot(t2, d)).x;
    out[((w + 17) + 1)] = float3((dot(n, d) + params[0]), dot(t1, d), dot(t2, d)).y;
    out[((w + 17) + 2)] = float3((dot(n, d) + params[0]), dot(t1, d), dot(t2, d)).z;
    out[(w + 20)] = float3(max(params[1], min(params[2], (pen.x * params[4]))), max(params[1], min(params[2], (pen.y * params[4]))), max(params[1], min(params[2], (pen.z * params[4])))).x;
    out[((w + 20) + 1)] = float3(max(params[1], min(params[2], (pen.x * params[4]))), max(params[1], min(params[2], (pen.y * params[4]))), max(params[1], min(params[2], (pen.z * params[4])))).y;
    out[((w + 20) + 2)] = float3(max(params[1], min(params[2], (pen.x * params[4]))), max(params[1], min(params[2], (pen.y * params[4]))), max(params[1], min(params[2], (pen.z * params[4])))).z;
    out[(w + 23)] = (lam * (params[3] * params[4])).x;
    out[((w + 23) + 1)] = (lam * (params[3] * params[4])).y;
    out[((w + 23) + 2)] = (lam * (params[3] * params[4])).z;
    out[(w + 26)] = stick;
    out[(w + 27)] = params[5];
    out[(w + 28)] = cross(rAw, n).x;
    out[((w + 28) + 1)] = cross(rAw, n).y;
    out[((w + 28) + 2)] = cross(rAw, n).z;
    out[(w + 31)] = cross(rAw, t1).x;
    out[((w + 31) + 1)] = cross(rAw, t1).y;
    out[((w + 31) + 2)] = cross(rAw, t1).z;
    out[(w + 34)] = cross(rAw, t2).x;
    out[((w + 34) + 1)] = cross(rAw, t2).y;
    out[((w + 34) + 2)] = cross(rAw, t2).z;
    out[(w + 37)] = cross(rBw, n).x;
    out[((w + 37) + 1)] = cross(rBw, n).y;
    out[((w + 37) + 2)] = cross(rBw, n).z;
    out[(w + 40)] = cross(rBw, t1).x;
    out[((w + 40) + 1)] = cross(rBw, t1).y;
    out[((w + 40) + 2)] = cross(rBw, t1).z;
    out[(w + 43)] = cross(rBw, t2).x;
    out[((w + 43) + 1)] = cross(rBw, t2).y;
    out[((w + 43) + 2)] = cross(rBw, t2).z;
  }
}
