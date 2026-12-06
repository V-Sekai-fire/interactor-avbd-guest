#include "/home/fire/slang/include/slang-cpp-prelude.h"

#ifdef SLANG_PRELUDE_NAMESPACE
using namespace SLANG_PRELUDE_NAMESPACE;
#endif


#line 35 "out/avbd_solve.slang"
struct GlobalParams_0
{
    RWStructuredBuffer<float> body_0;
    RWStructuredBuffer<float> contact_0;
    StructuredBuffer<uint32_t> offsets_0;
    StructuredBuffer<uint32_t> list_0;
    RWStructuredBuffer<uint32_t> sizes_0;
    StructuredBuffer<float> params_0;
};


#line 35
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


#line 14 "out/avbd_solve.slang"
static Vector<float, 3>  quatDiff_0(Vector<float, 4>  a_0, Vector<float, 4>  b_0)
{

#line 15
    float _S1 = - a_0.x;

#line 15
    float _S2 = b_0.y;

#line 15
    float _S3 = a_0.y;

#line 15
    float _S4 = b_0.x;

#line 15
    float _S5 = a_0.z;

#line 15
    float _S6 = b_0.w;

#line 15
    float _S7 = a_0.w;

#line 15
    float _S8 = b_0.z;

#line 15
    return Vector<float, 3> (2.0f * (_S1 * _S2 + _S3 * _S4 - _S5 * _S6 + _S7 * _S8), 2.0f * (_S1 * _S8 + _S3 * _S6 + _S5 * _S4 - _S7 * _S2), 2.0f * (_S1 * _S6 - _S3 * _S8 + _S5 * _S2 + _S7 * _S4));
}


#line 27
static Vector<float, 3>  evaluate_0(uint32_t co_0, Vector<float, 3>  * cv_0, float * scale_0, float * bound_0, KernelContext_0 * kernelContext_0)
{

#line 28
    uint32_t oa_0 = uint32_t(*(&(kernelContext_0->globalParams_0->contact_0)[co_0])) * 24U;
    uint32_t ob_0 = uint32_t(*(&(kernelContext_0->globalParams_0->contact_0)[co_0 + 1U])) * 24U;
    Vector<float, 3>  dla_0 = Vector<float, 3> (*(&(kernelContext_0->globalParams_0->body_0)[oa_0]), *(&(kernelContext_0->globalParams_0->body_0)[oa_0 + 1U]), *(&(kernelContext_0->globalParams_0->body_0)[oa_0 + 2U]));
    Vector<float, 3>  dlb_0 = Vector<float, 3> (*(&(kernelContext_0->globalParams_0->body_0)[ob_0]), *(&(kernelContext_0->globalParams_0->body_0)[ob_0 + 1U]), *(&(kernelContext_0->globalParams_0->body_0)[ob_0 + 2U]));
    uint32_t _S9 = oa_0 + 3U;

#line 32
    uint32_t _S10 = oa_0 + 7U;

#line 32
    Vector<float, 3>  daa_0 = quatDiff_0(Vector<float, 4> (*(&(kernelContext_0->globalParams_0->body_0)[_S9]), *(&(kernelContext_0->globalParams_0->body_0)[_S9 + 1U]), *(&(kernelContext_0->globalParams_0->body_0)[_S9 + 2U]), *(&(kernelContext_0->globalParams_0->body_0)[_S9 + 3U])), Vector<float, 4> (*(&(kernelContext_0->globalParams_0->body_0)[_S10]), *(&(kernelContext_0->globalParams_0->body_0)[_S10 + 1U]), *(&(kernelContext_0->globalParams_0->body_0)[_S10 + 2U]), *(&(kernelContext_0->globalParams_0->body_0)[_S10 + 3U])));
    uint32_t _S11 = ob_0 + 3U;

#line 33
    uint32_t _S12 = ob_0 + 7U;

#line 33
    Vector<float, 3>  dab_0 = quatDiff_0(Vector<float, 4> (*(&(kernelContext_0->globalParams_0->body_0)[_S11]), *(&(kernelContext_0->globalParams_0->body_0)[_S11 + 1U]), *(&(kernelContext_0->globalParams_0->body_0)[_S11 + 2U]), *(&(kernelContext_0->globalParams_0->body_0)[_S11 + 3U])), Vector<float, 4> (*(&(kernelContext_0->globalParams_0->body_0)[_S12]), *(&(kernelContext_0->globalParams_0->body_0)[_S12 + 1U]), *(&(kernelContext_0->globalParams_0->body_0)[_S12 + 2U]), *(&(kernelContext_0->globalParams_0->body_0)[_S12 + 3U])));
    uint32_t _S13 = co_0 + 17U;
    uint32_t _S14 = co_0 + 2U;

#line 35
    uint32_t _S15 = _S14 + 1U;

#line 35
    uint32_t _S16 = _S14 + 2U;

#line 35
    uint32_t _S17 = co_0 + 28U;

#line 35
    uint32_t _S18 = co_0 + 37U;

#line 35
    float _S19 = *(&(kernelContext_0->globalParams_0->contact_0)[_S13]) * (1.0f - kernelContext_0->globalParams_0->params_0.Load(0U)) + dot_0(Vector<float, 3> (*(&(kernelContext_0->globalParams_0->contact_0)[_S14]), *(&(kernelContext_0->globalParams_0->contact_0)[_S15]), *(&(kernelContext_0->globalParams_0->contact_0)[_S16])), dla_0) + dot_0(Vector<float, 3> (*(&(kernelContext_0->globalParams_0->contact_0)[_S17]), *(&(kernelContext_0->globalParams_0->contact_0)[_S17 + 1U]), *(&(kernelContext_0->globalParams_0->contact_0)[_S17 + 2U])), daa_0) - dot_0(Vector<float, 3> (*(&(kernelContext_0->globalParams_0->contact_0)[_S14]), *(&(kernelContext_0->globalParams_0->contact_0)[_S15]), *(&(kernelContext_0->globalParams_0->contact_0)[_S16])), dlb_0) - dot_0(Vector<float, 3> (*(&(kernelContext_0->globalParams_0->contact_0)[_S18]), *(&(kernelContext_0->globalParams_0->contact_0)[_S18 + 1U]), *(&(kernelContext_0->globalParams_0->contact_0)[_S18 + 2U])), dab_0);

#line 35
    uint32_t _S20 = co_0 + 5U;

#line 35
    uint32_t _S21 = _S20 + 1U;

#line 35
    uint32_t _S22 = _S20 + 2U;

#line 35
    uint32_t _S23 = co_0 + 31U;

#line 35
    uint32_t _S24 = co_0 + 40U;

#line 35
    float _S25 = *(&(kernelContext_0->globalParams_0->contact_0)[_S13 + 1U]) * (1.0f - kernelContext_0->globalParams_0->params_0.Load(0U)) + dot_0(Vector<float, 3> (*(&(kernelContext_0->globalParams_0->contact_0)[_S20]), *(&(kernelContext_0->globalParams_0->contact_0)[_S21]), *(&(kernelContext_0->globalParams_0->contact_0)[_S22])), dla_0) + dot_0(Vector<float, 3> (*(&(kernelContext_0->globalParams_0->contact_0)[_S23]), *(&(kernelContext_0->globalParams_0->contact_0)[_S23 + 1U]), *(&(kernelContext_0->globalParams_0->contact_0)[_S23 + 2U])), daa_0) - dot_0(Vector<float, 3> (*(&(kernelContext_0->globalParams_0->contact_0)[_S20]), *(&(kernelContext_0->globalParams_0->contact_0)[_S21]), *(&(kernelContext_0->globalParams_0->contact_0)[_S22])), dlb_0) - dot_0(Vector<float, 3> (*(&(kernelContext_0->globalParams_0->contact_0)[_S24]), *(&(kernelContext_0->globalParams_0->contact_0)[_S24 + 1U]), *(&(kernelContext_0->globalParams_0->contact_0)[_S24 + 2U])), dab_0);

#line 35
    uint32_t _S26 = co_0 + 8U;

#line 35
    uint32_t _S27 = _S26 + 1U;

#line 35
    uint32_t _S28 = _S26 + 2U;

#line 35
    uint32_t _S29 = co_0 + 34U;

#line 35
    uint32_t _S30 = co_0 + 43U;

#line 35
    float _S31 = *(&(kernelContext_0->globalParams_0->contact_0)[_S13 + 2U]) * (1.0f - kernelContext_0->globalParams_0->params_0.Load(0U)) + dot_0(Vector<float, 3> (*(&(kernelContext_0->globalParams_0->contact_0)[_S26]), *(&(kernelContext_0->globalParams_0->contact_0)[_S27]), *(&(kernelContext_0->globalParams_0->contact_0)[_S28])), dla_0) + dot_0(Vector<float, 3> (*(&(kernelContext_0->globalParams_0->contact_0)[_S29]), *(&(kernelContext_0->globalParams_0->contact_0)[_S29 + 1U]), *(&(kernelContext_0->globalParams_0->contact_0)[_S29 + 2U])), daa_0) - dot_0(Vector<float, 3> (*(&(kernelContext_0->globalParams_0->contact_0)[_S26]), *(&(kernelContext_0->globalParams_0->contact_0)[_S27]), *(&(kernelContext_0->globalParams_0->contact_0)[_S28])), dlb_0) - dot_0(Vector<float, 3> (*(&(kernelContext_0->globalParams_0->contact_0)[_S30]), *(&(kernelContext_0->globalParams_0->contact_0)[_S30 + 1U]), *(&(kernelContext_0->globalParams_0->contact_0)[_S30 + 2U])), dab_0);

#line 35
    *cv_0 = Vector<float, 3> (_S19, _S25, _S31);
    uint32_t _S32 = co_0 + 20U;
    uint32_t _S33 = co_0 + 23U;
    float _S34 = (F32_min((*(&(kernelContext_0->globalParams_0->contact_0)[_S32]) * _S19 + *(&(kernelContext_0->globalParams_0->contact_0)[_S33])), (0.0f)));
    float f1_0 = *(&(kernelContext_0->globalParams_0->contact_0)[_S32 + 1U]) * _S25 + *(&(kernelContext_0->globalParams_0->contact_0)[_S33 + 1U]);
    float f2_0 = *(&(kernelContext_0->globalParams_0->contact_0)[_S32 + 2U]) * _S31 + *(&(kernelContext_0->globalParams_0->contact_0)[_S33 + 2U]);
    *bound_0 = (F32_abs((_S34))) * *(&(kernelContext_0->globalParams_0->contact_0)[co_0 + 27U]);
    float _S35 = (F32_sqrt((f1_0 * f1_0 + f2_0 * f2_0)));

#line 42
    *scale_0 = _S35;

#line 42
    bool _S36;
    if(_S35 > (*bound_0))
    {

#line 43
        _S36 = (*scale_0) > 0.0f;

#line 43
    }
    else
    {

#line 43
        _S36 = false;

#line 43
    }

#line 43
    float f1_1;

#line 43
    float f2_1;

#line 43
    if(_S36)
    {
        float _S37 = f2_0 * (*bound_0 / *scale_0);

#line 45
        f1_1 = f1_0 * (*bound_0 / *scale_0);

#line 45
        f2_1 = _S37;

#line 43
    }
    else
    {

#line 43
        f1_1 = f1_0;

#line 43
        f2_1 = f2_0;

#line 43
    }



    return Vector<float, 3> (_S34, f1_1, f2_1);
}


#line 18
static Vector<float, 4>  quatAdd_0(Vector<float, 4>  q_0, Vector<float, 3>  d_0)
{

#line 19
    float _S38 = q_0.x;

#line 19
    float _S39 = d_0.x;

#line 19
    float _S40 = q_0.y;

#line 19
    float _S41 = d_0.y;

#line 19
    float _S42 = q_0.z;

#line 19
    float _S43 = d_0.z;

#line 19
    float _S44 = q_0.w;

#line 19
    float w_0 = _S38 - 0.5f * (_S39 * _S40 + _S41 * _S42 + _S43 * _S44);
    float x_1 = _S40 + 0.5f * (_S39 * _S38 + _S41 * _S44 - _S43 * _S42);
    float y_1 = _S42 + 0.5f * (_S41 * _S38 + _S43 * _S40 - _S39 * _S44);
    float z_0 = _S44 + 0.5f * (_S43 * _S38 + _S39 * _S42 - _S41 * _S40);
    float inv_0 = 1.0f / (F32_sqrt((w_0 * w_0 + x_1 * x_1 + y_1 * y_1 + z_0 * z_0)));
    return Vector<float, 4> (w_0 * inv_0, x_1 * inv_0, y_1 * inv_0, z_0 * inv_0);
}


#line 51
void _main_0(void* _S45, void* entryPointParams_0, void* globalParams_1)
{

#line 51
    uint32_t k_0;

#line 51
    float l00_0;

#line 51
    uint32_t _S46;

#line 51
    GlobalParams_0* _S47;

#line 51
    KernelContext_0 kernelContext_1;

#line 51
    (&kernelContext_1)->globalParams_0 = (slang_bit_cast<GlobalParams_0*>(globalParams_1));

#line 51
    uint32_t it_0 = 0U;

#line 51
    uint32_t moved_0 = 1U;


    for(;;)
    {

#line 54
        _S47 = (&kernelContext_1)->globalParams_0;

#line 54
        bool _S48;

#line 54
        if(it_0 < (*(&((&kernelContext_1)->globalParams_0->sizes_0)[2U])))
        {

#line 54
            _S48 = moved_0 == 1U;

#line 54
        }
        else
        {

#line 54
            _S48 = false;

#line 54
        }

#line 54
        if(_S48)
        {
        }
        else
        {

#line 54
            break;
        }

#line 54
        uint32_t moved_1 = 0U;

#line 54
        uint32_t i_0 = 0U;

        for(;;)
        {

#line 56
            if(i_0 < (*(&((&kernelContext_1)->globalParams_0->sizes_0)[0U])))
            {
            }
            else
            {

#line 56
                break;
            }

#line 57
            uint32_t o_0 = i_0 * 24U;
            uint32_t _S49 = o_0 + 1U;

#line 58
            uint32_t _S50 = o_0 + 2U;

#line 58
            Vector<float, 3>  dl_0 = Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->body_0)[o_0]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S49]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S50]));
            uint32_t _S51 = o_0 + 3U;

#line 59
            uint32_t _S52 = _S51 + 1U;

#line 59
            uint32_t _S53 = _S51 + 2U;

#line 59
            uint32_t _S54 = _S51 + 3U;

#line 59
            Vector<float, 4>  q_1 = Vector<float, 4> (*(&((&kernelContext_1)->globalParams_0->body_0)[_S51]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S52]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S53]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S54]));
            float * _S55 = (&((&kernelContext_1)->globalParams_0->body_0)[o_0 + 18U]);
            float * _S56 = (&((&kernelContext_1)->globalParams_0->body_0)[o_0 + 19U]);

#line 83
            uint32_t _S57 = o_0 + 11U;

#line 83
            Vector<float, 3>  _S58 = (dl_0 - Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->body_0)[_S57]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S57 + 1U]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S57 + 2U]))) * (Vector<float, 3> )*_S55;
            uint32_t _S59 = o_0 + 14U;

#line 84
            Vector<float, 3>  _S60 = quatDiff_0(q_1, Vector<float, 4> (*(&((&kernelContext_1)->globalParams_0->body_0)[_S59]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S59 + 1U]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S59 + 2U]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S59 + 3U]))) * (Vector<float, 3> )*_S56;
            uint32_t _S61 = (&kernelContext_1)->globalParams_0->offsets_0.Load(i_0);

#line 85
            l00_0 = *_S55;

#line 85
            float l10_0 = 0.0f;

#line 85
            float l11_0 = *_S55;

#line 85
            float l20_0 = 0.0f;

#line 85
            float l21_0 = 0.0f;

#line 85
            float l22_0 = *_S55;

#line 85
            float a00_0 = *_S56;

#line 85
            float a10_0 = 0.0f;

#line 85
            float a11_0 = *_S56;

#line 85
            float a20_0 = 0.0f;

#line 85
            float a21_0 = 0.0f;

#line 85
            float a22_0 = *_S56;

#line 85
            float c00_0 = 0.0f;

#line 85
            float c01_0 = 0.0f;

#line 85
            float c02_0 = 0.0f;

#line 85
            float c10_0 = 0.0f;

#line 85
            float c11_0 = 0.0f;

#line 85
            float c12_0 = 0.0f;

#line 85
            float c20_0 = 0.0f;

#line 85
            float c21_0 = 0.0f;

#line 85
            float c22_0 = 0.0f;

#line 85
            Vector<float, 3>  bl_0 = _S58;

#line 85
            Vector<float, 3>  ba_0 = _S60;

#line 85
            k_0 = _S61;

#line 85
            for(;;)
            {

#line 85
                uint32_t _S62 = i_0 + 1U;

#line 85
                _S46 = _S62;

#line 85
                if(k_0 < ((&kernelContext_1)->globalParams_0->offsets_0).Load(_S62))
                {
                }
                else
                {

#line 85
                    break;
                }

#line 86
                uint32_t co_1 = (&kernelContext_1)->globalParams_0->list_0.Load(k_0) * 46U;
                Vector<float, 3>  cv_1 = (Vector<float, 3> )0.0f;
                float scale_1 = 0.0f;
                float bound_1 = 0.0f;

#line 89
                Vector<float, 3>  _S63 = evaluate_0(co_1, &cv_1, &scale_1, &bound_1, &kernelContext_1);

                bool isA_0 = uint32_t(*(&((&kernelContext_1)->globalParams_0->contact_0)[co_1])) == i_0;

#line 91
                float sg_0;
                if(isA_0)
                {

#line 92
                    sg_0 = 1.0f;

#line 92
                }
                else
                {

#line 92
                    sg_0 = -1.0f;

#line 92
                }

#line 92
                uint32_t jo_0;
                if(isA_0)
                {

#line 93
                    jo_0 = 28U;

#line 93
                }
                else
                {

#line 93
                    jo_0 = 37U;

#line 93
                }
                uint32_t _S64 = co_1 + 20U;

#line 94
                uint32_t _S65 = co_1 + 2U;

#line 94
                uint32_t _S66 = _S65 + 1U;

#line 94
                uint32_t _S67 = _S65 + 2U;

#line 100
                uint32_t _S68 = co_1 + jo_0;

#line 100
                uint32_t _S69 = _S68 + 1U;

#line 100
                uint32_t _S70 = _S68 + 2U;

#line 115
                float _S71 = _S63.x;

                uint32_t _S72 = co_1 + 21U;

#line 117
                uint32_t _S73 = co_1 + 5U;

#line 117
                uint32_t _S74 = _S73 + 1U;

#line 117
                uint32_t _S75 = _S73 + 2U;

#line 123
                uint32_t _S76 = _S68 + 3U;

#line 123
                uint32_t _S77 = _S76 + 1U;

#line 123
                uint32_t _S78 = _S76 + 2U;

#line 138
                float _S79 = _S63.y;

                uint32_t _S80 = co_1 + 22U;

#line 140
                uint32_t _S81 = co_1 + 8U;

#line 140
                uint32_t _S82 = _S81 + 1U;

#line 140
                uint32_t _S83 = _S81 + 2U;

#line 140
                float _S84 = l00_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S64]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S65]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S66]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S67])) * (Vector<float, 3> )sg_0).x * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S65]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S66]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S67])) * (Vector<float, 3> )sg_0).x) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).x * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).x) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).x * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).x);
                float _S85 = l10_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S64]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S65]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S66]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S67])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S65]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S66]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S67])) * (Vector<float, 3> )sg_0).x) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).x) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).x);
                float _S86 = l11_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S64]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S65]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S66]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S67])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S65]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S66]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S67])) * (Vector<float, 3> )sg_0).y) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).y) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).y);
                float _S87 = l20_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S64]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S65]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S66]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S67])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S65]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S66]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S67])) * (Vector<float, 3> )sg_0).x) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).x) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).x);
                float _S88 = l21_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S64]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S65]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S66]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S67])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S65]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S66]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S67])) * (Vector<float, 3> )sg_0).y) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).y) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).y);
                float _S89 = l22_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S64]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S65]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S66]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S67])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S65]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S66]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S67])) * (Vector<float, 3> )sg_0).z) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).z) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).z);
                uint32_t _S90 = _S68 + 6U;

#line 146
                uint32_t _S91 = _S90 + 1U;

#line 146
                uint32_t _S92 = _S90 + 2U;

#line 146
                float _S93 = a00_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S64]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S68]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S69]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S70])) * (Vector<float, 3> )sg_0).x * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S68]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S69]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S70])) * (Vector<float, 3> )sg_0).x) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).x * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).x) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S92])) * (Vector<float, 3> )sg_0).x * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S92])) * (Vector<float, 3> )sg_0).x);
                float _S94 = a10_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S64]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S68]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S69]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S70])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S68]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S69]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S70])) * (Vector<float, 3> )sg_0).x) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).x) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S92])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S92])) * (Vector<float, 3> )sg_0).x);
                float _S95 = a11_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S64]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S68]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S69]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S70])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S68]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S69]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S70])) * (Vector<float, 3> )sg_0).y) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).y) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S92])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S92])) * (Vector<float, 3> )sg_0).y);
                float _S96 = a20_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S64]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S68]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S69]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S70])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S68]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S69]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S70])) * (Vector<float, 3> )sg_0).x) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).x) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S92])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S92])) * (Vector<float, 3> )sg_0).x);
                float _S97 = a21_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S64]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S68]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S69]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S70])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S68]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S69]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S70])) * (Vector<float, 3> )sg_0).y) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).y) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S92])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S92])) * (Vector<float, 3> )sg_0).y);
                float _S98 = a22_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S64]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S68]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S69]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S70])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S68]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S69]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S70])) * (Vector<float, 3> )sg_0).z) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).z) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S92])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S92])) * (Vector<float, 3> )sg_0).z);
                float _S99 = c00_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S64]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S68]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S69]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S70])) * (Vector<float, 3> )sg_0).x * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S65]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S66]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S67])) * (Vector<float, 3> )sg_0).x) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).x * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).x) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S92])) * (Vector<float, 3> )sg_0).x * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).x);
                float _S100 = c01_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S64]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S68]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S69]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S70])) * (Vector<float, 3> )sg_0).x * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S65]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S66]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S67])) * (Vector<float, 3> )sg_0).y) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).x * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).y) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S92])) * (Vector<float, 3> )sg_0).x * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).y);
                float _S101 = c02_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S64]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S68]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S69]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S70])) * (Vector<float, 3> )sg_0).x * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S65]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S66]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S67])) * (Vector<float, 3> )sg_0).z) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).x * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).z) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S92])) * (Vector<float, 3> )sg_0).x * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).z);
                float _S102 = c10_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S64]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S68]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S69]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S70])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S65]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S66]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S67])) * (Vector<float, 3> )sg_0).x) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).x) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S92])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).x);
                float _S103 = c11_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S64]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S68]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S69]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S70])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S65]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S66]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S67])) * (Vector<float, 3> )sg_0).y) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).y) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S92])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).y);
                float _S104 = c12_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S64]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S68]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S69]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S70])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S65]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S66]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S67])) * (Vector<float, 3> )sg_0).z) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).z) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S92])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).z);
                float _S105 = c20_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S64]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S68]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S69]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S70])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S65]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S66]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S67])) * (Vector<float, 3> )sg_0).x) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).x) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S92])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).x);
                float _S106 = c21_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S64]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S68]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S69]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S70])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S65]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S66]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S67])) * (Vector<float, 3> )sg_0).y) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).y) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S92])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).y);
                float _S107 = c22_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S64]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S68]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S69]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S70])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S65]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S66]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S67])) * (Vector<float, 3> )sg_0).z) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).z) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S92])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).z);
                float _S108 = _S63.z;

#line 161
                Vector<float, 3>  _S109 = bl_0 + Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S65]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S66]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S67])) * (Vector<float, 3> )sg_0 * (Vector<float, 3> )_S71 + Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0 * (Vector<float, 3> )_S79 + Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0 * (Vector<float, 3> )_S108;
                Vector<float, 3>  _S110 = ba_0 + Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S68]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S69]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S70])) * (Vector<float, 3> )sg_0 * (Vector<float, 3> )_S71 + Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0 * (Vector<float, 3> )_S79 + Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S92])) * (Vector<float, 3> )sg_0 * (Vector<float, 3> )_S108;

#line 85
                uint32_t k_1 = k_0 + 1U;

#line 85
                l00_0 = _S84;

#line 85
                l10_0 = _S85;

#line 85
                l11_0 = _S86;

#line 85
                l20_0 = _S87;

#line 85
                l21_0 = _S88;

#line 85
                l22_0 = _S89;

#line 85
                a00_0 = _S93;

#line 85
                a10_0 = _S94;

#line 85
                a11_0 = _S95;

#line 85
                a20_0 = _S96;

#line 85
                a21_0 = _S97;

#line 85
                a22_0 = _S98;

#line 85
                c00_0 = _S99;

#line 85
                c01_0 = _S100;

#line 85
                c02_0 = _S101;

#line 85
                c10_0 = _S102;

#line 85
                c11_0 = _S103;

#line 85
                c12_0 = _S104;

#line 85
                c20_0 = _S105;

#line 85
                c21_0 = _S106;

#line 85
                c22_0 = _S107;

#line 85
                bl_0 = _S109;

#line 85
                ba_0 = _S110;

#line 85
                k_0 = k_1;

#line 85
            }

#line 164
            float L21_0 = l10_0 / l00_0;
            float L31_0 = l20_0 / l00_0;
            float L41_0 = c00_0 / l00_0;
            float L51_0 = c10_0 / l00_0;
            float L61_0 = c20_0 / l00_0;

            float D2_0 = l11_0 - L21_0 * L21_0 * l00_0;
            float L32_0 = (l21_0 - L21_0 * L31_0 * l00_0) / D2_0;
            float L42_0 = (c01_0 - L21_0 * L41_0 * l00_0) / D2_0;
            float L52_0 = (c11_0 - L21_0 * L51_0 * l00_0) / D2_0;
            float L62_0 = (c21_0 - L21_0 * L61_0 * l00_0) / D2_0;
            float D3_0 = l22_0 - (L31_0 * L31_0 * l00_0 + L32_0 * L32_0 * D2_0);
            float L43_0 = (c02_0 - L31_0 * L41_0 * l00_0 - L32_0 * L42_0 * D2_0) / D3_0;
            float L53_0 = (c12_0 - L31_0 * L51_0 * l00_0 - L32_0 * L52_0 * D2_0) / D3_0;
            float L63_0 = (c22_0 - L31_0 * L61_0 * l00_0 - L32_0 * L62_0 * D2_0) / D3_0;
            float D4_0 = a00_0 - (L41_0 * L41_0 * l00_0 + L42_0 * L42_0 * D2_0 + L43_0 * L43_0 * D3_0);
            float L54_0 = (a10_0 - L41_0 * L51_0 * l00_0 - L42_0 * L52_0 * D2_0 - L43_0 * L53_0 * D3_0) / D4_0;
            float L64_0 = (a20_0 - L41_0 * L61_0 * l00_0 - L42_0 * L62_0 * D2_0 - L43_0 * L63_0 * D3_0) / D4_0;
            float D5_0 = a11_0 - (L51_0 * L51_0 * l00_0 + L52_0 * L52_0 * D2_0 + L53_0 * L53_0 * D3_0 + L54_0 * L54_0 * D4_0);
            float L65_0 = (a21_0 - L51_0 * L61_0 * l00_0 - L52_0 * L62_0 * D2_0 - L53_0 * L63_0 * D3_0 - L54_0 * L64_0 * D4_0) / D5_0;

            float y1_0 = - bl_0.x;
            float y2_0 = - bl_0.y - L21_0 * y1_0;
            float y3_0 = - bl_0.z - L31_0 * y1_0 - L32_0 * y2_0;
            float y4_0 = - ba_0.x - L41_0 * y1_0 - L42_0 * y2_0 - L43_0 * y3_0;
            float y5_0 = - ba_0.y - L51_0 * y1_0 - L52_0 * y2_0 - L53_0 * y3_0 - L54_0 * y4_0;

            float xa2_0 = (- ba_0.z - L61_0 * y1_0 - L62_0 * y2_0 - L63_0 * y3_0 - L64_0 * y4_0 - L65_0 * y5_0) / (a22_0 - (L61_0 * L61_0 * l00_0 + L62_0 * L62_0 * D2_0 + L63_0 * L63_0 * D3_0 + L64_0 * L64_0 * D4_0 + L65_0 * L65_0 * D5_0));
            float xa1_0 = y5_0 / D5_0 - L65_0 * xa2_0;
            float xa0_0 = y4_0 / D4_0 - L54_0 * xa1_0 - L64_0 * xa2_0;
            float xl2_0 = y3_0 / D3_0 - L43_0 * xa0_0 - L53_0 * xa1_0 - L63_0 * xa2_0;
            float xl1_0 = y2_0 / D2_0 - L32_0 * xl2_0 - L42_0 * xa0_0 - L52_0 * xa1_0 - L62_0 * xa2_0;

            Vector<float, 3>  xl_0 = Vector<float, 3> (y1_0 / l00_0 - L21_0 * xl1_0 - L31_0 * xl2_0 - L41_0 * xa0_0 - L51_0 * xa1_0 - L61_0 * xa2_0, xl1_0, xl2_0);
            Vector<float, 3>  xa_0 = Vector<float, 3> (xa0_0, xa1_0, xa2_0);
            Vector<float, 3>  _S111 = dl_0 + xl_0;

#line 199
            *(&((&kernelContext_1)->globalParams_0->body_0)[o_0]) = _S111.x;
            *(&((&kernelContext_1)->globalParams_0->body_0)[_S49]) = _S111.y;
            *(&((&kernelContext_1)->globalParams_0->body_0)[_S50]) = _S111.z;
            Vector<float, 4>  _S112 = quatAdd_0(q_1, xa_0);

#line 202
            *(&((&kernelContext_1)->globalParams_0->body_0)[_S51]) = _S112.x;
            *(&((&kernelContext_1)->globalParams_0->body_0)[_S52]) = _S112.y;
            *(&((&kernelContext_1)->globalParams_0->body_0)[_S53]) = _S112.z;
            *(&((&kernelContext_1)->globalParams_0->body_0)[_S54]) = _S112.w;

#line 205
            bool _S113;
            if((dot_0(xl_0, xl_0)) >= ((&kernelContext_1)->globalParams_0->params_0).Load(4U))
            {

#line 206
                _S113 = true;

#line 206
            }
            else
            {

#line 206
                _S113 = (dot_0(xa_0, xa_0) * (&kernelContext_1)->globalParams_0->params_0.Load(5U) * (&kernelContext_1)->globalParams_0->params_0.Load(5U)) >= ((&kernelContext_1)->globalParams_0->params_0).Load(4U);

#line 206
            }

#line 206
            if(_S113)
            {

#line 206
                moved_1 = 1U;

#line 206
            }

#line 56
            i_0 = _S46;

#line 56
        }

#line 56
        k_0 = 0U;

#line 210
        for(;;)
        {

#line 210
            if(k_0 < (*(&((&kernelContext_1)->globalParams_0->sizes_0)[1U])))
            {
            }
            else
            {

#line 210
                break;
            }

#line 211
            uint32_t co_2 = k_0 * 46U;
            Vector<float, 3>  cv_2 = (Vector<float, 3> )0.0f;
            float scale_2 = 0.0f;
            float bound_2 = 0.0f;

#line 214
            Vector<float, 3>  _S114 = evaluate_0(co_2, &cv_2, &scale_2, &bound_2, &kernelContext_1);

            uint32_t _S115 = co_2 + 23U;

#line 216
            float _S116 = _S114.x;

#line 216
            *(&((&kernelContext_1)->globalParams_0->contact_0)[_S115]) = _S116;
            *(&((&kernelContext_1)->globalParams_0->contact_0)[_S115 + 1U]) = _S114.y;
            *(&((&kernelContext_1)->globalParams_0->contact_0)[_S115 + 2U]) = _S114.z;
            if(_S116 < 0.0f)
            {

#line 220
                uint32_t _S117 = co_2 + 20U;

#line 220
                *(&((&kernelContext_1)->globalParams_0->contact_0)[_S117]) = (F32_min((*(&((&kernelContext_1)->globalParams_0->contact_0)[_S117]) + (&kernelContext_1)->globalParams_0->params_0.Load(1U) * (F32_abs((cv_2.x)))), ((&kernelContext_1)->globalParams_0->params_0.Load(2U))));

#line 219
            }


            if(scale_2 <= bound_2)
            {

#line 223
                uint32_t _S118 = co_2 + 21U;

#line 223
                *(&((&kernelContext_1)->globalParams_0->contact_0)[_S118]) = (F32_min((*(&((&kernelContext_1)->globalParams_0->contact_0)[_S118]) + (&kernelContext_1)->globalParams_0->params_0.Load(1U) * (F32_abs((cv_2.y)))), ((&kernelContext_1)->globalParams_0->params_0.Load(2U))));
                uint32_t _S119 = co_2 + 22U;

#line 224
                *(&((&kernelContext_1)->globalParams_0->contact_0)[_S119]) = (F32_min((*(&((&kernelContext_1)->globalParams_0->contact_0)[_S119]) + (&kernelContext_1)->globalParams_0->params_0.Load(1U) * (F32_abs((cv_2.z)))), ((&kernelContext_1)->globalParams_0->params_0.Load(2U))));
                float * _S120 = (&((&kernelContext_1)->globalParams_0->contact_0)[co_2 + 26U]);

#line 225
                if((F32_sqrt((cv_2.y * cv_2.y + cv_2.z * cv_2.z))) < ((&kernelContext_1)->globalParams_0->params_0).Load(3U))
                {

#line 225
                    l00_0 = 1.0f;

#line 225
                }
                else
                {

#line 225
                    l00_0 = 0.0f;

#line 225
                }

#line 225
                *_S120 = l00_0;

#line 222
            }

#line 210
            k_0 = k_0 + 1U;

#line 210
        }

#line 210
        it_0 = it_0 + 1U;

#line 210
        moved_0 = moved_1;

#line 54
    }

#line 230
    *(&(_S47->sizes_0)[3U]) = it_0;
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
