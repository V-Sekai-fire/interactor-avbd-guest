#include "/home/fire/slang/include/slang-cpp-prelude.h"

#ifdef SLANG_PRELUDE_NAMESPACE
using namespace SLANG_PRELUDE_NAMESPACE;
#endif


#line 72 "out/avbd_contacts.slang"
struct GlobalParams_0
{
    StructuredBuffer<float> request_0;
    StructuredBuffer<uint32_t> oldRange_0;
    StructuredBuffer<Vector<float, 4> > rotation_0;
    StructuredBuffer<float> old_0;
    RWStructuredBuffer<float> out_0;
    StructuredBuffer<uint32_t> sizes_0;
    StructuredBuffer<float> params_0;
};


#line 72
struct KernelContext_0
{
    GlobalParams_0* globalParams_0;
};


#line 10945 "hlsl.meta.slang"
static float dot_0(Vector<float, 3>  x_0, Vector<float, 3>  y_0)
{

#line 10972
    return x_0.x * y_0.x + x_0.y * y_0.y + x_0.z * y_0.z;
}


#line 10291
static Vector<float, 3>  cross_0(Vector<float, 3>  left_0, Vector<float, 3>  right_0)
{

#line 10305
    float _S1 = left_0.y;

#line 10305
    float _S2 = right_0.z;

#line 10305
    float _S3 = left_0.z;

#line 10305
    float _S4 = right_0.y;
    float _S5 = right_0.x;

#line 10306
    float _S6 = left_0.x;

#line 10304
    return Vector<float, 3> (_S1 * _S2 - _S3 * _S4, _S3 * _S5 - _S6 * _S2, _S6 * _S4 - _S1 * _S5);
}


#line 22 "out/avbd_contacts.slang"
static Vector<float, 3>  rotateInverse_0(Vector<float, 4>  q_0, Vector<float, 3>  p_0)
{

#line 23
    Vector<float, 3>  uq_0 = - Vector<float, 3> (q_0.y, q_0.z, q_0.w);
    Vector<float, 3>  tq_0 = cross_0(uq_0, p_0) * (Vector<float, 3> )2.0f;
    return p_0 + tq_0 * (Vector<float, 3> )q_0.x + cross_0(uq_0, tq_0);
}


#line 16
static Vector<float, 3>  rotate_0(Vector<float, 4>  q_1, Vector<float, 3>  p_1)
{

#line 17
    Vector<float, 3>  uq_1 = Vector<float, 3> (q_1.y, q_1.z, q_1.w);
    Vector<float, 3>  tq_1 = cross_0(uq_1, p_1) * (Vector<float, 3> )2.0f;
    return p_1 + tq_1 * (Vector<float, 3> )q_1.x + cross_0(uq_1, tq_1);
}


#line 29
void _main_0(void* _S7, void* entryPointParams_0, void* globalParams_1)
{

#line 29
    Vector<float, 3>  bAnchor_0;

#line 29
    KernelContext_0 kernelContext_0;

#line 29
    (&kernelContext_0)->globalParams_0 = (slang_bit_cast<GlobalParams_0*>(globalParams_1));

#line 29
    uint32_t r_0 = 0U;
    for(;;)
    {

#line 30
        if(r_0 < ((&kernelContext_0)->globalParams_0->sizes_0).Load(0U))
        {
        }
        else
        {

#line 30
            break;
        }

#line 31
        uint32_t ro_0 = r_0 * 16U;
        uint32_t a_0 = uint32_t((&kernelContext_0)->globalParams_0->request_0.Load(ro_0));
        uint32_t b_0 = uint32_t((&kernelContext_0)->globalParams_0->request_0.Load(ro_0 + 1U));
        uint32_t _S8 = ro_0 + 2U;

#line 34
        float _S9 = (&kernelContext_0)->globalParams_0->request_0.Load(_S8);

#line 34
        float _S10 = (&kernelContext_0)->globalParams_0->request_0.Load(_S8 + 1U);

#line 34
        float _S11 = (&kernelContext_0)->globalParams_0->request_0.Load(_S8 + 2U);

#line 34
        Vector<float, 3>  n_0 = Vector<float, 3> (_S9, _S10, _S11);
        Vector<float, 4>  qa_0 = (&kernelContext_0)->globalParams_0->rotation_0.Load(a_0);
        Vector<float, 4>  qb_0 = (&kernelContext_0)->globalParams_0->rotation_0.Load(b_0);
        uint32_t _S12 = ro_0 + 5U;

#line 37
        Vector<float, 3>  _S13 = rotateInverse_0(qa_0, Vector<float, 3> ((&kernelContext_0)->globalParams_0->request_0.Load(_S12), (&kernelContext_0)->globalParams_0->request_0.Load(_S12 + 1U), (&kernelContext_0)->globalParams_0->request_0.Load(_S12 + 2U)));
        uint32_t _S14 = ro_0 + 8U;

#line 38
        Vector<float, 3>  rB_0 = rotateInverse_0(qb_0, Vector<float, 3> ((&kernelContext_0)->globalParams_0->request_0.Load(_S14), (&kernelContext_0)->globalParams_0->request_0.Load(_S14 + 1U), (&kernelContext_0)->globalParams_0->request_0.Load(_S14 + 2U)));
        Vector<float, 3>  _S15 = (Vector<float, 3> )0.0f;

#line 39
        Vector<float, 3>  bAnchor_1 = rB_0;

#line 39
        uint32_t found_0 = 0U;

#line 39
        uint32_t k_0 = 0U;

#line 45
        for(;;)
        {

#line 45
            uint32_t _S16 = r_0 * 2U;

#line 45
            if(k_0 < ((&kernelContext_0)->globalParams_0->oldRange_0).Load(_S16 + 1U))
            {
            }
            else
            {

#line 45
                break;
            }

#line 46
            uint32_t o_0 = ((&kernelContext_0)->globalParams_0->oldRange_0.Load(_S16) + k_0) * 46U;
            uint32_t _S17 = o_0 + 14U;

#line 47
            uint32_t _S18 = o_0 + 15U;

#line 47
            uint32_t _S19 = o_0 + 16U;

#line 47
            Vector<float, 3>  dd_0 = Vector<float, 3> ((&kernelContext_0)->globalParams_0->old_0.Load(_S17), (&kernelContext_0)->globalParams_0->old_0.Load(_S18), (&kernelContext_0)->globalParams_0->old_0.Load(_S19)) - bAnchor_1;
            if((dot_0(dd_0, dd_0)) < ((&kernelContext_0)->globalParams_0->params_0).Load(6U))
            {

#line 49
                uint32_t _S20 = o_0 + 1U;
                if(((&kernelContext_0)->globalParams_0->old_0).Load(o_0 + 26U) > 0.5f)
                {

#line 50
                    bAnchor_0 = Vector<float, 3> ((&kernelContext_0)->globalParams_0->old_0.Load(_S17), (&kernelContext_0)->globalParams_0->old_0.Load(_S18), (&kernelContext_0)->globalParams_0->old_0.Load(_S19));

#line 50
                }
                else
                {

#line 50
                    bAnchor_0 = bAnchor_1;

#line 50
                }

#line 50
                bAnchor_1 = bAnchor_0;

#line 50
                found_0 = _S20;

#line 48
            }

#line 45
            k_0 = k_0 + 1U;

#line 45
        }

#line 45
        Vector<float, 3>  rB_1;

#line 45
        Vector<float, 3>  pen_0;

#line 45
        Vector<float, 3>  lam_0;

#line 45
        float stick_0;

#line 55
        if(found_0 > 0U)
        {

#line 56
            uint32_t o_1 = found_0 - 1U;
            float stick_1 = (&kernelContext_0)->globalParams_0->old_0.Load(o_1 + 26U);
            Vector<float, 3>  _S21 = Vector<float, 3> ((&kernelContext_0)->globalParams_0->old_0.Load(o_1 + 20U), (&kernelContext_0)->globalParams_0->old_0.Load(o_1 + 21U), (&kernelContext_0)->globalParams_0->old_0.Load(o_1 + 22U));
            Vector<float, 3>  _S22 = Vector<float, 3> ((&kernelContext_0)->globalParams_0->old_0.Load(o_1 + 23U), (&kernelContext_0)->globalParams_0->old_0.Load(o_1 + 24U), (&kernelContext_0)->globalParams_0->old_0.Load(o_1 + 25U));
            if(stick_1 > 0.5f)
            {
                Vector<float, 3>  _S23 = Vector<float, 3> ((&kernelContext_0)->globalParams_0->old_0.Load(o_1 + 14U), (&kernelContext_0)->globalParams_0->old_0.Load(o_1 + 15U), (&kernelContext_0)->globalParams_0->old_0.Load(o_1 + 16U));

#line 62
                bAnchor_0 = Vector<float, 3> ((&kernelContext_0)->globalParams_0->old_0.Load(o_1 + 11U), (&kernelContext_0)->globalParams_0->old_0.Load(o_1 + 12U), (&kernelContext_0)->globalParams_0->old_0.Load(o_1 + 13U));

#line 62
                rB_1 = _S23;

#line 60
            }
            else
            {

#line 60
                bAnchor_0 = _S13;

#line 60
                rB_1 = rB_0;

#line 60
            }

#line 60
            pen_0 = _S21;

#line 60
            lam_0 = _S22;

#line 60
            stick_0 = stick_1;

#line 55
        }
        else
        {

#line 55
            bAnchor_0 = _S13;

#line 55
            rB_1 = rB_0;

#line 55
            pen_0 = _S15;

#line 55
            lam_0 = _S15;

#line 55
            stick_0 = 0.0f;

#line 55
        }

#line 55
        Vector<float, 3>  t1_0;

#line 65
        if((F32_abs((_S9))) > (F32_abs((_S11))))
        {

#line 65
            t1_0 = Vector<float, 3> (- _S10, _S9, 0.0f);

#line 65
        }
        else
        {

#line 65
            t1_0 = Vector<float, 3> (0.0f, - _S11, _S10);

#line 65
        }
        Vector<float, 3>  t1_1 = t1_0 * (Vector<float, 3> )(1.0f / (F32_sqrt((dot_0(t1_0, t1_0)))));
        Vector<float, 3>  t2_0 = cross_0(n_0, t1_1);
        Vector<float, 3>  rAw_0 = rotate_0(qa_0, bAnchor_0);
        Vector<float, 3>  rBw_0 = rotate_0(qb_0, rB_1);
        uint32_t _S24 = ro_0 + 11U;

#line 70
        Vector<float, 3>  d_0 = Vector<float, 3> ((&kernelContext_0)->globalParams_0->request_0.Load(_S24), (&kernelContext_0)->globalParams_0->request_0.Load(_S24 + 1U), (&kernelContext_0)->globalParams_0->request_0.Load(_S24 + 2U)) + rAw_0 - rBw_0;
        uint32_t w_0 = r_0 * 46U;
        *(&((&kernelContext_0)->globalParams_0->out_0)[w_0]) = float(a_0);
        *(&((&kernelContext_0)->globalParams_0->out_0)[w_0 + 1U]) = float(b_0);
        uint32_t _S25 = w_0 + 2U;

#line 74
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S25]) = _S9;
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S25 + 1U]) = _S10;
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S25 + 2U]) = _S11;
        uint32_t _S26 = w_0 + 5U;

#line 77
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S26]) = t1_1.x;
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S26 + 1U]) = t1_1.y;
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S26 + 2U]) = t1_1.z;
        uint32_t _S27 = w_0 + 8U;

#line 80
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S27]) = t2_0.x;
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S27 + 1U]) = t2_0.y;
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S27 + 2U]) = t2_0.z;
        uint32_t _S28 = w_0 + 11U;

#line 83
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S28]) = bAnchor_0.x;
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S28 + 1U]) = bAnchor_0.y;
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S28 + 2U]) = bAnchor_0.z;
        uint32_t _S29 = w_0 + 14U;

#line 86
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S29]) = rB_1.x;
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S29 + 1U]) = rB_1.y;
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S29 + 2U]) = rB_1.z;
        uint32_t _S30 = w_0 + 17U;

#line 89
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S30]) = dot_0(n_0, d_0) + (&kernelContext_0)->globalParams_0->params_0.Load(0U);
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S30 + 1U]) = dot_0(t1_1, d_0);
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S30 + 2U]) = dot_0(t2_0, d_0);
        uint32_t _S31 = w_0 + 20U;

#line 92
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S31]) = (F32_max(((&kernelContext_0)->globalParams_0->params_0.Load(1U)), ((F32_min(((&kernelContext_0)->globalParams_0->params_0.Load(2U)), (pen_0.x * (&kernelContext_0)->globalParams_0->params_0.Load(4U)))))));
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S31 + 1U]) = (F32_max(((&kernelContext_0)->globalParams_0->params_0.Load(1U)), ((F32_min(((&kernelContext_0)->globalParams_0->params_0.Load(2U)), (pen_0.y * (&kernelContext_0)->globalParams_0->params_0.Load(4U)))))));
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S31 + 2U]) = (F32_max(((&kernelContext_0)->globalParams_0->params_0.Load(1U)), ((F32_min(((&kernelContext_0)->globalParams_0->params_0.Load(2U)), (pen_0.z * (&kernelContext_0)->globalParams_0->params_0.Load(4U)))))));
        uint32_t _S32 = w_0 + 23U;

#line 95
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S32]) = (lam_0 * (Vector<float, 3> )((&kernelContext_0)->globalParams_0->params_0.Load(3U) * (&kernelContext_0)->globalParams_0->params_0.Load(4U))).x;
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S32 + 1U]) = (lam_0 * (Vector<float, 3> )((&kernelContext_0)->globalParams_0->params_0.Load(3U) * (&kernelContext_0)->globalParams_0->params_0.Load(4U))).y;
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S32 + 2U]) = (lam_0 * (Vector<float, 3> )((&kernelContext_0)->globalParams_0->params_0.Load(3U) * (&kernelContext_0)->globalParams_0->params_0.Load(4U))).z;
        *(&((&kernelContext_0)->globalParams_0->out_0)[w_0 + 26U]) = stick_0;
        *(&((&kernelContext_0)->globalParams_0->out_0)[w_0 + 27U]) = (&kernelContext_0)->globalParams_0->params_0.Load(5U);
        uint32_t _S33 = w_0 + 28U;

#line 100
        Vector<float, 3>  _S34 = cross_0(rAw_0, n_0);

#line 100
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S33]) = _S34.x;
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S33 + 1U]) = _S34.y;
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S33 + 2U]) = _S34.z;
        uint32_t _S35 = w_0 + 31U;

#line 103
        Vector<float, 3>  _S36 = cross_0(rAw_0, t1_1);

#line 103
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S35]) = _S36.x;
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S35 + 1U]) = _S36.y;
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S35 + 2U]) = _S36.z;
        uint32_t _S37 = w_0 + 34U;

#line 106
        Vector<float, 3>  _S38 = cross_0(rAw_0, t2_0);

#line 106
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S37]) = _S38.x;
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S37 + 1U]) = _S38.y;
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S37 + 2U]) = _S38.z;
        uint32_t _S39 = w_0 + 37U;

#line 109
        Vector<float, 3>  _S40 = cross_0(rBw_0, n_0);

#line 109
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S39]) = _S40.x;
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S39 + 1U]) = _S40.y;
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S39 + 2U]) = _S40.z;
        uint32_t _S41 = w_0 + 40U;

#line 112
        Vector<float, 3>  _S42 = cross_0(rBw_0, t1_1);

#line 112
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S41]) = _S42.x;
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S41 + 1U]) = _S42.y;
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S41 + 2U]) = _S42.z;
        uint32_t _S43 = w_0 + 43U;

#line 115
        Vector<float, 3>  _S44 = cross_0(rBw_0, t2_0);

#line 115
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S43]) = _S44.x;
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S43 + 1U]) = _S44.y;
        *(&((&kernelContext_0)->globalParams_0->out_0)[_S43 + 2U]) = _S44.z;

#line 30
        r_0 = r_0 + 1U;

#line 30
    }

#line 119
    return;
}

// [numthreads(1, 1, 1)]
SLANG_PRELUDE_EXPORT
void main_0_Thread(ComputeThreadVaryingInput* varyingInput, void* entryPointParams, void* globalParams)
{
    _main_0(varyingInput, entryPointParams, globalParams);
}
// [numthreads(1, 1, 1)]
SLANG_PRELUDE_EXPORT
void main_0_Group(ComputeVaryingInput* varyingInput, void* entryPointParams, void* globalParams)
{
    ComputeThreadVaryingInput threadInput = {};
    threadInput.groupID = varyingInput->startGroupID;
    _main_0(&threadInput, entryPointParams, globalParams);
}
// [numthreads(1, 1, 1)]
SLANG_PRELUDE_EXPORT
void main_0(ComputeVaryingInput* varyingInput, void* entryPointParams, void* globalParams)
{
    ComputeVaryingInput vi = *varyingInput;
    ComputeVaryingInput groupVaryingInput = {};
    for (uint32_t z = vi.startGroupID.z; z < vi.endGroupID.z; ++z)
    {
        groupVaryingInput.startGroupID.z = z;
        for (uint32_t y = vi.startGroupID.y; y < vi.endGroupID.y; ++y)
        {
            groupVaryingInput.startGroupID.y = y;
            for (uint32_t x = vi.startGroupID.x; x < vi.endGroupID.x; ++x)
            {
                groupVaryingInput.startGroupID.x = x;
                main_0_Group(&groupVaryingInput, entryPointParams, globalParams);
            }
        }
    }
}
