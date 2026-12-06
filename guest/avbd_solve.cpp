#include "/home/fire/slang/include/slang-cpp-prelude.h"

#ifdef SLANG_PRELUDE_NAMESPACE
using namespace SLANG_PRELUDE_NAMESPACE;
#endif


#line 35 "out/avbd_solve.slang"
struct GlobalParams_0
{
    RWStructuredBuffer<float> body_0;
    RWStructuredBuffer<float> contact_0;
    StructuredBuffer<int32_t> offsets_0;
    StructuredBuffer<int32_t> list_0;
    RWStructuredBuffer<int32_t> sizes_0;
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
static Vector<float, 3>  evaluate_0(int32_t co_0, Vector<float, 3>  * cv_0, float * scale_0, float * bound_0, KernelContext_0 * kernelContext_0)
{

#line 28
    int32_t oa_0 = int32_t(*(&(kernelContext_0->globalParams_0->contact_0)[co_0])) * int(24);
    int32_t ob_0 = int32_t(*(&(kernelContext_0->globalParams_0->contact_0)[co_0 + int(1)])) * int(24);
    Vector<float, 3>  dla_0 = Vector<float, 3> (*(&(kernelContext_0->globalParams_0->body_0)[oa_0]), *(&(kernelContext_0->globalParams_0->body_0)[oa_0 + int(1)]), *(&(kernelContext_0->globalParams_0->body_0)[oa_0 + int(2)]));
    Vector<float, 3>  dlb_0 = Vector<float, 3> (*(&(kernelContext_0->globalParams_0->body_0)[ob_0]), *(&(kernelContext_0->globalParams_0->body_0)[ob_0 + int(1)]), *(&(kernelContext_0->globalParams_0->body_0)[ob_0 + int(2)]));
    int32_t _S9 = oa_0 + int(20);

#line 32
    Vector<float, 3>  daa_0 = Vector<float, 3> (*(&(kernelContext_0->globalParams_0->body_0)[_S9]), *(&(kernelContext_0->globalParams_0->body_0)[_S9 + int(1)]), *(&(kernelContext_0->globalParams_0->body_0)[_S9 + int(2)]));
    int32_t _S10 = ob_0 + int(20);

#line 33
    Vector<float, 3>  dab_0 = Vector<float, 3> (*(&(kernelContext_0->globalParams_0->body_0)[_S10]), *(&(kernelContext_0->globalParams_0->body_0)[_S10 + int(1)]), *(&(kernelContext_0->globalParams_0->body_0)[_S10 + int(2)]));
    int32_t _S11 = co_0 + int(17);
    int32_t _S12 = co_0 + int(2);

#line 35
    int32_t _S13 = _S12 + int(1);

#line 35
    int32_t _S14 = _S12 + int(2);

#line 35
    int32_t _S15 = co_0 + int(28);

#line 35
    int32_t _S16 = co_0 + int(37);

#line 35
    float _S17 = *(&(kernelContext_0->globalParams_0->contact_0)[_S11]) * (1.0f - kernelContext_0->globalParams_0->params_0.Load(int(0))) + dot_0(Vector<float, 3> (*(&(kernelContext_0->globalParams_0->contact_0)[_S12]), *(&(kernelContext_0->globalParams_0->contact_0)[_S13]), *(&(kernelContext_0->globalParams_0->contact_0)[_S14])), dla_0) + dot_0(Vector<float, 3> (*(&(kernelContext_0->globalParams_0->contact_0)[_S15]), *(&(kernelContext_0->globalParams_0->contact_0)[_S15 + int(1)]), *(&(kernelContext_0->globalParams_0->contact_0)[_S15 + int(2)])), daa_0) - dot_0(Vector<float, 3> (*(&(kernelContext_0->globalParams_0->contact_0)[_S12]), *(&(kernelContext_0->globalParams_0->contact_0)[_S13]), *(&(kernelContext_0->globalParams_0->contact_0)[_S14])), dlb_0) - dot_0(Vector<float, 3> (*(&(kernelContext_0->globalParams_0->contact_0)[_S16]), *(&(kernelContext_0->globalParams_0->contact_0)[_S16 + int(1)]), *(&(kernelContext_0->globalParams_0->contact_0)[_S16 + int(2)])), dab_0);

#line 35
    int32_t _S18 = co_0 + int(5);

#line 35
    int32_t _S19 = _S18 + int(1);

#line 35
    int32_t _S20 = _S18 + int(2);

#line 35
    int32_t _S21 = co_0 + int(31);

#line 35
    int32_t _S22 = co_0 + int(40);

#line 35
    float _S23 = *(&(kernelContext_0->globalParams_0->contact_0)[_S11 + int(1)]) * (1.0f - kernelContext_0->globalParams_0->params_0.Load(int(0))) + dot_0(Vector<float, 3> (*(&(kernelContext_0->globalParams_0->contact_0)[_S18]), *(&(kernelContext_0->globalParams_0->contact_0)[_S19]), *(&(kernelContext_0->globalParams_0->contact_0)[_S20])), dla_0) + dot_0(Vector<float, 3> (*(&(kernelContext_0->globalParams_0->contact_0)[_S21]), *(&(kernelContext_0->globalParams_0->contact_0)[_S21 + int(1)]), *(&(kernelContext_0->globalParams_0->contact_0)[_S21 + int(2)])), daa_0) - dot_0(Vector<float, 3> (*(&(kernelContext_0->globalParams_0->contact_0)[_S18]), *(&(kernelContext_0->globalParams_0->contact_0)[_S19]), *(&(kernelContext_0->globalParams_0->contact_0)[_S20])), dlb_0) - dot_0(Vector<float, 3> (*(&(kernelContext_0->globalParams_0->contact_0)[_S22]), *(&(kernelContext_0->globalParams_0->contact_0)[_S22 + int(1)]), *(&(kernelContext_0->globalParams_0->contact_0)[_S22 + int(2)])), dab_0);

#line 35
    int32_t _S24 = co_0 + int(8);

#line 35
    int32_t _S25 = _S24 + int(1);

#line 35
    int32_t _S26 = _S24 + int(2);

#line 35
    int32_t _S27 = co_0 + int(34);

#line 35
    int32_t _S28 = co_0 + int(43);

#line 35
    float _S29 = *(&(kernelContext_0->globalParams_0->contact_0)[_S11 + int(2)]) * (1.0f - kernelContext_0->globalParams_0->params_0.Load(int(0))) + dot_0(Vector<float, 3> (*(&(kernelContext_0->globalParams_0->contact_0)[_S24]), *(&(kernelContext_0->globalParams_0->contact_0)[_S25]), *(&(kernelContext_0->globalParams_0->contact_0)[_S26])), dla_0) + dot_0(Vector<float, 3> (*(&(kernelContext_0->globalParams_0->contact_0)[_S27]), *(&(kernelContext_0->globalParams_0->contact_0)[_S27 + int(1)]), *(&(kernelContext_0->globalParams_0->contact_0)[_S27 + int(2)])), daa_0) - dot_0(Vector<float, 3> (*(&(kernelContext_0->globalParams_0->contact_0)[_S24]), *(&(kernelContext_0->globalParams_0->contact_0)[_S25]), *(&(kernelContext_0->globalParams_0->contact_0)[_S26])), dlb_0) - dot_0(Vector<float, 3> (*(&(kernelContext_0->globalParams_0->contact_0)[_S28]), *(&(kernelContext_0->globalParams_0->contact_0)[_S28 + int(1)]), *(&(kernelContext_0->globalParams_0->contact_0)[_S28 + int(2)])), dab_0);

#line 35
    *cv_0 = Vector<float, 3> (_S17, _S23, _S29);
    int32_t _S30 = co_0 + int(20);
    int32_t _S31 = co_0 + int(23);
    float _S32 = (F32_min((*(&(kernelContext_0->globalParams_0->contact_0)[_S30]) * _S17 + *(&(kernelContext_0->globalParams_0->contact_0)[_S31])), (0.0f)));
    float f1_0 = *(&(kernelContext_0->globalParams_0->contact_0)[_S30 + int(1)]) * _S23 + *(&(kernelContext_0->globalParams_0->contact_0)[_S31 + int(1)]);
    float f2_0 = *(&(kernelContext_0->globalParams_0->contact_0)[_S30 + int(2)]) * _S29 + *(&(kernelContext_0->globalParams_0->contact_0)[_S31 + int(2)]);
    *bound_0 = (F32_abs((_S32))) * *(&(kernelContext_0->globalParams_0->contact_0)[co_0 + int(27)]);
    float _S33 = (F32_sqrt((f1_0 * f1_0 + f2_0 * f2_0)));

#line 42
    *scale_0 = _S33;

#line 42
    bool _S34;
    if(_S33 > (*bound_0))
    {

#line 43
        _S34 = (*scale_0) > 0.0f;

#line 43
    }
    else
    {

#line 43
        _S34 = false;

#line 43
    }

#line 43
    float f1_1;

#line 43
    float f2_1;

#line 43
    if(_S34)
    {
        float _S35 = f2_0 * (*bound_0 / *scale_0);

#line 45
        f1_1 = f1_0 * (*bound_0 / *scale_0);

#line 45
        f2_1 = _S35;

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



    return Vector<float, 3> (_S32, f1_1, f2_1);
}


#line 18
static Vector<float, 4>  quatAdd_0(Vector<float, 4>  q_0, Vector<float, 3>  d_0)
{

#line 19
    float _S36 = q_0.x;

#line 19
    float _S37 = d_0.x;

#line 19
    float _S38 = q_0.y;

#line 19
    float _S39 = d_0.y;

#line 19
    float _S40 = q_0.z;

#line 19
    float _S41 = d_0.z;

#line 19
    float _S42 = q_0.w;

#line 19
    float w_0 = _S36 - 0.5f * (_S37 * _S38 + _S39 * _S40 + _S41 * _S42);
    float x_1 = _S38 + 0.5f * (_S37 * _S36 + _S39 * _S42 - _S41 * _S40);
    float y_1 = _S40 + 0.5f * (_S39 * _S36 + _S41 * _S38 - _S37 * _S42);
    float z_0 = _S42 + 0.5f * (_S41 * _S36 + _S37 * _S40 - _S39 * _S38);
    float inv_0 = 1.0f / (F32_sqrt((w_0 * w_0 + x_1 * x_1 + y_1 * y_1 + z_0 * z_0)));
    return Vector<float, 4> (w_0 * inv_0, x_1 * inv_0, y_1 * inv_0, z_0 * inv_0);
}


#line 51
void _main_0(void* _S43, void* entryPointParams_0, void* globalParams_1)
{

#line 51
    uint32_t k_0;

#line 51
    float l00_0;

#line 51
    uint32_t _S44;

#line 51
    GlobalParams_0* _S45;

#line 51
    KernelContext_0 kernelContext_1;

#line 51
    (&kernelContext_1)->globalParams_0 = (slang_bit_cast<GlobalParams_0*>(globalParams_1));

#line 51
    uint32_t i_0 = 0U;
    for(;;)
    {

#line 52
        _S45 = (&kernelContext_1)->globalParams_0;

#line 52
        if(i_0 < uint32_t(*(&((&kernelContext_1)->globalParams_0->sizes_0)[int(0)]) + int(1)))
        {
        }
        else
        {

#line 52
            break;
        }

#line 53
        uint32_t _S46 = i_0 * 24U;

#line 53
        uint32_t _S47 = _S46 + 20U;

#line 53
        uint32_t _S48 = _S46 + 3U;

#line 53
        uint32_t _S49 = _S48 + 1U;

#line 53
        uint32_t _S50 = _S48 + 2U;

#line 53
        uint32_t _S51 = _S48 + 3U;

#line 53
        uint32_t _S52 = _S46 + 7U;

#line 53
        uint32_t _S53 = _S52 + 1U;

#line 53
        uint32_t _S54 = _S52 + 2U;

#line 53
        uint32_t _S55 = _S52 + 3U;

#line 53
        *(&((&kernelContext_1)->globalParams_0->body_0)[_S47]) = quatDiff_0(Vector<float, 4> (*(&((&kernelContext_1)->globalParams_0->body_0)[_S48]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S49]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S50]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S51])), Vector<float, 4> (*(&((&kernelContext_1)->globalParams_0->body_0)[_S52]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S53]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S54]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S55]))).x;
        *(&((&kernelContext_1)->globalParams_0->body_0)[_S47 + 1U]) = quatDiff_0(Vector<float, 4> (*(&((&kernelContext_1)->globalParams_0->body_0)[_S48]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S49]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S50]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S51])), Vector<float, 4> (*(&((&kernelContext_1)->globalParams_0->body_0)[_S52]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S53]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S54]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S55]))).y;
        *(&((&kernelContext_1)->globalParams_0->body_0)[_S47 + 2U]) = quatDiff_0(Vector<float, 4> (*(&((&kernelContext_1)->globalParams_0->body_0)[_S48]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S49]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S50]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S51])), Vector<float, 4> (*(&((&kernelContext_1)->globalParams_0->body_0)[_S52]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S53]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S54]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S55]))).z;

#line 52
        i_0 = i_0 + 1U;

#line 52
    }

#line 52
    int32_t it_0 = int(0);

#line 52
    int32_t moved_0 = int(1);

#line 59
    for(;;)
    {

#line 59
        bool _S56;

#line 59
        if(it_0 < (*(&(_S45->sizes_0)[int(2)])))
        {

#line 59
            _S56 = moved_0 == int(1);

#line 59
        }
        else
        {

#line 59
            _S56 = false;

#line 59
        }

#line 59
        if(_S56)
        {
        }
        else
        {

#line 59
            break;
        }

#line 59
        int32_t moved_1 = int(0);

#line 59
        i_0 = 0U;

        for(;;)
        {

#line 61
            if(i_0 < uint32_t(*(&(_S45->sizes_0)[int(0)])))
            {
            }
            else
            {

#line 61
                break;
            }

#line 62
            int32_t o_0 = int32_t(i_0 * 24U);
            int32_t _S57 = o_0 + int(1);

#line 63
            int32_t _S58 = o_0 + int(2);

#line 63
            Vector<float, 3>  dl_0 = Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->body_0)[o_0]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S57]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S58]));
            int32_t _S59 = o_0 + int(3);

#line 64
            int32_t _S60 = _S59 + int(1);

#line 64
            int32_t _S61 = _S59 + int(2);

#line 64
            int32_t _S62 = _S59 + int(3);

#line 64
            Vector<float, 4>  q_1 = Vector<float, 4> (*(&((&kernelContext_1)->globalParams_0->body_0)[_S59]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S60]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S61]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S62]));
            float * _S63 = (&((&kernelContext_1)->globalParams_0->body_0)[o_0 + int(18)]);
            float * _S64 = (&((&kernelContext_1)->globalParams_0->body_0)[o_0 + int(19)]);

#line 88
            int32_t _S65 = o_0 + int(11);

#line 88
            Vector<float, 3>  _S66 = (dl_0 - Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->body_0)[_S65]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S65 + int(1)]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S65 + int(2)]))) * (Vector<float, 3> )*_S63;
            int32_t _S67 = o_0 + int(14);

#line 89
            Vector<float, 3>  _S68 = quatDiff_0(q_1, Vector<float, 4> (*(&((&kernelContext_1)->globalParams_0->body_0)[_S67]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S67 + int(1)]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S67 + int(2)]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S67 + int(3)]))) * (Vector<float, 3> )*_S64;
            uint32_t _S69 = uint32_t((&kernelContext_1)->globalParams_0->offsets_0.Load(i_0));

#line 90
            l00_0 = *_S63;

#line 90
            float l10_0 = 0.0f;

#line 90
            float l11_0 = *_S63;

#line 90
            float l20_0 = 0.0f;

#line 90
            float l21_0 = 0.0f;

#line 90
            float l22_0 = *_S63;

#line 90
            float a00_0 = *_S64;

#line 90
            float a10_0 = 0.0f;

#line 90
            float a11_0 = *_S64;

#line 90
            float a20_0 = 0.0f;

#line 90
            float a21_0 = 0.0f;

#line 90
            float a22_0 = *_S64;

#line 90
            float c00_0 = 0.0f;

#line 90
            float c01_0 = 0.0f;

#line 90
            float c02_0 = 0.0f;

#line 90
            float c10_0 = 0.0f;

#line 90
            float c11_0 = 0.0f;

#line 90
            float c12_0 = 0.0f;

#line 90
            float c20_0 = 0.0f;

#line 90
            float c21_0 = 0.0f;

#line 90
            float c22_0 = 0.0f;

#line 90
            Vector<float, 3>  bl_0 = _S66;

#line 90
            Vector<float, 3>  ba_0 = _S68;

#line 90
            k_0 = _S69;

#line 90
            for(;;)
            {

#line 90
                uint32_t _S70 = i_0 + 1U;

#line 90
                _S44 = _S70;

#line 90
                if(k_0 < uint32_t((&kernelContext_1)->globalParams_0->offsets_0.Load(_S70)))
                {
                }
                else
                {

#line 90
                    break;
                }

#line 91
                int32_t co_1 = (&kernelContext_1)->globalParams_0->list_0.Load(k_0) * int(46);
                Vector<float, 3>  cv_1 = (Vector<float, 3> )0.0f;
                float scale_1 = 0.0f;
                float bound_1 = 0.0f;

#line 94
                Vector<float, 3>  _S71 = evaluate_0(co_1, &cv_1, &scale_1, &bound_1, &kernelContext_1);

                bool isA_0 = uint32_t(int32_t(*(&((&kernelContext_1)->globalParams_0->contact_0)[co_1]))) == i_0;

#line 96
                float sg_0;
                if(isA_0)
                {

#line 97
                    sg_0 = 1.0f;

#line 97
                }
                else
                {

#line 97
                    sg_0 = -1.0f;

#line 97
                }

#line 97
                int32_t jo_0;
                if(isA_0)
                {

#line 98
                    jo_0 = int(28);

#line 98
                }
                else
                {

#line 98
                    jo_0 = int(37);

#line 98
                }
                int32_t _S72 = co_1 + int(20);

#line 99
                int32_t _S73 = co_1 + int(2);

#line 99
                int32_t _S74 = _S73 + int(1);

#line 99
                int32_t _S75 = _S73 + int(2);

#line 105
                int32_t _S76 = co_1 + jo_0;

#line 105
                int32_t _S77 = _S76 + int(1);

#line 105
                int32_t _S78 = _S76 + int(2);

#line 120
                float _S79 = _S71.x;

                int32_t _S80 = co_1 + int(21);

#line 122
                int32_t _S81 = co_1 + int(5);

#line 122
                int32_t _S82 = _S81 + int(1);

#line 122
                int32_t _S83 = _S81 + int(2);

#line 128
                int32_t _S84 = _S76 + int(3);

#line 128
                int32_t _S85 = _S84 + int(1);

#line 128
                int32_t _S86 = _S84 + int(2);

#line 143
                float _S87 = _S71.y;

                int32_t _S88 = co_1 + int(22);

#line 145
                int32_t _S89 = co_1 + int(8);

#line 145
                int32_t _S90 = _S89 + int(1);

#line 145
                int32_t _S91 = _S89 + int(2);

#line 145
                float _S92 = l00_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).x * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).x) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).x * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).x) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S88]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S89]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91])) * (Vector<float, 3> )sg_0).x * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S89]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91])) * (Vector<float, 3> )sg_0).x);
                float _S93 = l10_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).x) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).x) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S88]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S89]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S89]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91])) * (Vector<float, 3> )sg_0).x);
                float _S94 = l11_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).y) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).y) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S88]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S89]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S89]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91])) * (Vector<float, 3> )sg_0).y);
                float _S95 = l20_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).x) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).x) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S88]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S89]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S89]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91])) * (Vector<float, 3> )sg_0).x);
                float _S96 = l21_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).y) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).y) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S88]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S89]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S89]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91])) * (Vector<float, 3> )sg_0).y);
                float _S97 = l22_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).z) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).z) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S88]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S89]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S89]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91])) * (Vector<float, 3> )sg_0).z);
                int32_t _S98 = _S76 + int(6);

#line 151
                int32_t _S99 = _S98 + int(1);

#line 151
                int32_t _S100 = _S98 + int(2);

#line 151
                float _S101 = a00_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).x * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).x) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S84]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S85]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S86])) * (Vector<float, 3> )sg_0).x * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S84]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S85]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S86])) * (Vector<float, 3> )sg_0).x) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S88]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S98]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S99]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S100])) * (Vector<float, 3> )sg_0).x * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S98]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S99]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S100])) * (Vector<float, 3> )sg_0).x);
                float _S102 = a10_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).x) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S84]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S85]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S86])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S84]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S85]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S86])) * (Vector<float, 3> )sg_0).x) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S88]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S98]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S99]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S100])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S98]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S99]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S100])) * (Vector<float, 3> )sg_0).x);
                float _S103 = a11_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).y) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S84]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S85]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S86])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S84]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S85]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S86])) * (Vector<float, 3> )sg_0).y) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S88]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S98]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S99]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S100])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S98]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S99]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S100])) * (Vector<float, 3> )sg_0).y);
                float _S104 = a20_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).x) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S84]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S85]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S86])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S84]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S85]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S86])) * (Vector<float, 3> )sg_0).x) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S88]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S98]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S99]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S100])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S98]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S99]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S100])) * (Vector<float, 3> )sg_0).x);
                float _S105 = a21_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).y) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S84]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S85]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S86])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S84]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S85]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S86])) * (Vector<float, 3> )sg_0).y) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S88]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S98]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S99]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S100])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S98]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S99]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S100])) * (Vector<float, 3> )sg_0).y);
                float _S106 = a22_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).z) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S84]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S85]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S86])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S84]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S85]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S86])) * (Vector<float, 3> )sg_0).z) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S88]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S98]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S99]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S100])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S98]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S99]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S100])) * (Vector<float, 3> )sg_0).z);
                float _S107 = c00_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).x * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).x) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S84]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S85]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S86])) * (Vector<float, 3> )sg_0).x * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).x) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S88]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S98]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S99]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S100])) * (Vector<float, 3> )sg_0).x * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S89]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91])) * (Vector<float, 3> )sg_0).x);
                float _S108 = c01_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).x * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).y) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S84]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S85]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S86])) * (Vector<float, 3> )sg_0).x * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).y) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S88]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S98]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S99]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S100])) * (Vector<float, 3> )sg_0).x * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S89]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91])) * (Vector<float, 3> )sg_0).y);
                float _S109 = c02_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).x * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).z) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S84]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S85]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S86])) * (Vector<float, 3> )sg_0).x * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).z) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S88]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S98]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S99]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S100])) * (Vector<float, 3> )sg_0).x * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S89]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91])) * (Vector<float, 3> )sg_0).z);
                float _S110 = c10_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).x) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S84]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S85]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S86])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).x) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S88]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S98]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S99]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S100])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S89]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91])) * (Vector<float, 3> )sg_0).x);
                float _S111 = c11_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).y) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S84]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S85]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S86])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).y) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S88]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S98]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S99]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S100])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S89]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91])) * (Vector<float, 3> )sg_0).y);
                float _S112 = c12_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).z) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S84]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S85]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S86])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).z) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S88]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S98]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S99]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S100])) * (Vector<float, 3> )sg_0).y * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S89]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91])) * (Vector<float, 3> )sg_0).z);
                float _S113 = c20_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).x) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S84]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S85]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S86])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).x) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S88]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S98]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S99]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S100])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S89]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91])) * (Vector<float, 3> )sg_0).x);
                float _S114 = c21_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).y) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S84]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S85]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S86])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).y) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S88]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S98]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S99]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S100])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S89]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91])) * (Vector<float, 3> )sg_0).y);
                float _S115 = c22_0 + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S72]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0).z) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S80]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S84]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S85]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S86])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0).z) + *(&((&kernelContext_1)->globalParams_0->contact_0)[_S88]) * ((Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S98]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S99]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S100])) * (Vector<float, 3> )sg_0).z * (Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S89]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91])) * (Vector<float, 3> )sg_0).z);
                float _S116 = _S71.z;

#line 166
                Vector<float, 3>  _S117 = bl_0 + Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S73]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S74]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S75])) * (Vector<float, 3> )sg_0 * (Vector<float, 3> )_S79 + Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S81]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S82]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S83])) * (Vector<float, 3> )sg_0 * (Vector<float, 3> )_S87 + Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S89]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S90]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S91])) * (Vector<float, 3> )sg_0 * (Vector<float, 3> )_S116;
                Vector<float, 3>  _S118 = ba_0 + Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S76]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S77]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S78])) * (Vector<float, 3> )sg_0 * (Vector<float, 3> )_S79 + Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S84]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S85]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S86])) * (Vector<float, 3> )sg_0 * (Vector<float, 3> )_S87 + Vector<float, 3> (*(&((&kernelContext_1)->globalParams_0->contact_0)[_S98]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S99]), *(&((&kernelContext_1)->globalParams_0->contact_0)[_S100])) * (Vector<float, 3> )sg_0 * (Vector<float, 3> )_S116;

#line 90
                uint32_t k_1 = k_0 + 1U;

#line 90
                l00_0 = _S92;

#line 90
                l10_0 = _S93;

#line 90
                l11_0 = _S94;

#line 90
                l20_0 = _S95;

#line 90
                l21_0 = _S96;

#line 90
                l22_0 = _S97;

#line 90
                a00_0 = _S101;

#line 90
                a10_0 = _S102;

#line 90
                a11_0 = _S103;

#line 90
                a20_0 = _S104;

#line 90
                a21_0 = _S105;

#line 90
                a22_0 = _S106;

#line 90
                c00_0 = _S107;

#line 90
                c01_0 = _S108;

#line 90
                c02_0 = _S109;

#line 90
                c10_0 = _S110;

#line 90
                c11_0 = _S111;

#line 90
                c12_0 = _S112;

#line 90
                c20_0 = _S113;

#line 90
                c21_0 = _S114;

#line 90
                c22_0 = _S115;

#line 90
                bl_0 = _S117;

#line 90
                ba_0 = _S118;

#line 90
                k_0 = k_1;

#line 90
            }

#line 169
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
            Vector<float, 3>  _S119 = dl_0 + xl_0;

#line 204
            *(&((&kernelContext_1)->globalParams_0->body_0)[o_0]) = _S119.x;
            *(&((&kernelContext_1)->globalParams_0->body_0)[_S57]) = _S119.y;
            *(&((&kernelContext_1)->globalParams_0->body_0)[_S58]) = _S119.z;
            Vector<float, 4>  qn_0 = quatAdd_0(q_1, xa_0);
            *(&((&kernelContext_1)->globalParams_0->body_0)[_S59]) = qn_0.x;
            *(&((&kernelContext_1)->globalParams_0->body_0)[_S60]) = qn_0.y;
            *(&((&kernelContext_1)->globalParams_0->body_0)[_S61]) = qn_0.z;
            *(&((&kernelContext_1)->globalParams_0->body_0)[_S62]) = qn_0.w;
            int32_t _S120 = o_0 + int(20);

#line 212
            int32_t _S121 = o_0 + int(7);

#line 212
            int32_t _S122 = _S121 + int(1);

#line 212
            int32_t _S123 = _S121 + int(2);

#line 212
            int32_t _S124 = _S121 + int(3);

#line 212
            *(&((&kernelContext_1)->globalParams_0->body_0)[_S120]) = quatDiff_0(qn_0, Vector<float, 4> (*(&((&kernelContext_1)->globalParams_0->body_0)[_S121]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S122]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S123]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S124]))).x;
            *(&((&kernelContext_1)->globalParams_0->body_0)[_S120 + int(1)]) = quatDiff_0(qn_0, Vector<float, 4> (*(&((&kernelContext_1)->globalParams_0->body_0)[_S121]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S122]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S123]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S124]))).y;
            *(&((&kernelContext_1)->globalParams_0->body_0)[_S120 + int(2)]) = quatDiff_0(qn_0, Vector<float, 4> (*(&((&kernelContext_1)->globalParams_0->body_0)[_S121]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S122]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S123]), *(&((&kernelContext_1)->globalParams_0->body_0)[_S124]))).z;

#line 214
            bool _S125;
            if((dot_0(xl_0, xl_0)) >= ((&kernelContext_1)->globalParams_0->params_0).Load(int(4)))
            {

#line 215
                _S125 = true;

#line 215
            }
            else
            {

#line 215
                _S125 = (dot_0(xa_0, xa_0) * (&kernelContext_1)->globalParams_0->params_0.Load(int(5)) * (&kernelContext_1)->globalParams_0->params_0.Load(int(5))) >= ((&kernelContext_1)->globalParams_0->params_0).Load(int(4));

#line 215
            }

#line 215
            if(_S125)
            {

#line 215
                moved_1 = int(1);

#line 215
            }

#line 61
            i_0 = _S44;

#line 61
        }

#line 61
        k_0 = 0U;

#line 219
        for(;;)
        {

#line 219
            if(k_0 < uint32_t(*(&(_S45->sizes_0)[int(1)])))
            {
            }
            else
            {

#line 219
                break;
            }

#line 220
            int32_t co_2 = int32_t(k_0 * 46U);
            Vector<float, 3>  cv_2 = (Vector<float, 3> )0.0f;
            float scale_2 = 0.0f;
            float bound_2 = 0.0f;

#line 223
            Vector<float, 3>  _S126 = evaluate_0(co_2, &cv_2, &scale_2, &bound_2, &kernelContext_1);

            int32_t _S127 = co_2 + int(23);

#line 225
            float _S128 = _S126.x;

#line 225
            *(&((&kernelContext_1)->globalParams_0->contact_0)[_S127]) = _S128;
            *(&((&kernelContext_1)->globalParams_0->contact_0)[_S127 + int(1)]) = _S126.y;
            *(&((&kernelContext_1)->globalParams_0->contact_0)[_S127 + int(2)]) = _S126.z;
            if(_S128 < 0.0f)
            {

#line 229
                int32_t _S129 = co_2 + int(20);

#line 229
                *(&((&kernelContext_1)->globalParams_0->contact_0)[_S129]) = (F32_min((*(&((&kernelContext_1)->globalParams_0->contact_0)[_S129]) + (&kernelContext_1)->globalParams_0->params_0.Load(int(1)) * (F32_abs((cv_2.x)))), ((&kernelContext_1)->globalParams_0->params_0.Load(int(2)))));

#line 228
            }


            if(scale_2 <= bound_2)
            {

#line 232
                int32_t _S130 = co_2 + int(21);

#line 232
                *(&((&kernelContext_1)->globalParams_0->contact_0)[_S130]) = (F32_min((*(&((&kernelContext_1)->globalParams_0->contact_0)[_S130]) + (&kernelContext_1)->globalParams_0->params_0.Load(int(1)) * (F32_abs((cv_2.y)))), ((&kernelContext_1)->globalParams_0->params_0.Load(int(2)))));
                int32_t _S131 = co_2 + int(22);

#line 233
                *(&((&kernelContext_1)->globalParams_0->contact_0)[_S131]) = (F32_min((*(&((&kernelContext_1)->globalParams_0->contact_0)[_S131]) + (&kernelContext_1)->globalParams_0->params_0.Load(int(1)) * (F32_abs((cv_2.z)))), ((&kernelContext_1)->globalParams_0->params_0.Load(int(2)))));
                float * _S132 = (&((&kernelContext_1)->globalParams_0->contact_0)[co_2 + int(26)]);

#line 234
                if((F32_sqrt((cv_2.y * cv_2.y + cv_2.z * cv_2.z))) < ((&kernelContext_1)->globalParams_0->params_0).Load(int(3)))
                {

#line 234
                    l00_0 = 1.0f;

#line 234
                }
                else
                {

#line 234
                    l00_0 = 0.0f;

#line 234
                }

#line 234
                *_S132 = l00_0;

#line 231
            }

#line 219
            k_0 = k_0 + 1U;

#line 219
        }

#line 219
        it_0 = it_0 + int(1);

#line 219
        moved_0 = moved_1;

#line 59
    }

#line 239
    *(&(_S45->sizes_0)[int(3)]) = int32_t(uint32_t(it_0));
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
