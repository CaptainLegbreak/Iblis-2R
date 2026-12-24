// 0x0000000140FFE520  copies a float stream to pOut with every infinity or NaN replaced by zero: a value whose
// exponent bits are all set is masked out. A non-varying stream repeats its single value.

union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};

extern "C" __m128 _mm_loadu_ps(const float* p);
extern "C" __m128 _mm_load_ss(const float* p);
extern "C" __m128 _mm_set_ss(float fValue);
extern "C" __m128 _mm_shuffle_ps(__m128 a, __m128 b, unsigned int nImm);
extern "C" __m128 _mm_and_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_cmpneq_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_cmpneq_ss(__m128 a, __m128 b);
extern "C" void _mm_storeu_ps(float* p, __m128 a);
extern "C" void _mm_store_ss(float* p, __m128 a);

extern const __m128 g_00000001415E6C70;   // 0x00000001415E6C70
extern float g_0000000141F78F58;   // 0x0000000141F78F58

struct Float8_140FFE520
{
    __m128 a;
    __m128 b;
};

struct FloatStream_140FFE520
{
    const float* pData;
    unsigned int nCount;
    int bVarying;
};

// 0x0000000140FFE520
void sub_0000000140FFE520(float* pOut, const FloatStream_140FFE520& tStream)
{
    float* pVecEnd = pOut + tStream.nCount;
    int bVarying = tStream.bVarying;
    const float* pIn = tStream.pData;
    float* pEnd = pVecEnd;
    Float8_140FFE520 tSplat;
    if (!bVarying)
    {
        __m128 v = _mm_load_ss(pIn);
        v = _mm_shuffle_ps(v, v, 0);
        pIn = (const float*)&tSplat;
        tSplat.a = v;
        tSplat.b = v;
    }
    pVecEnd -= 8;
    if (pOut < pVecEnd)
    {
        __m128 tMask = g_00000001415E6C70;
        unsigned long long nStep = bVarying ? 0x20 : 0;
        do
        {
            const Float8_140FFE520* pv = (const Float8_140FFE520*)pIn;
            Float8_140FFE520* po = (Float8_140FFE520*)pOut;
            Float8_140FFE520 v = *pv;
            __m128 a = _mm_and_ps(v.a, tMask);
            __m128 b = _mm_and_ps(v.b, tMask);
            po->a = _mm_and_ps(_mm_cmpneq_ps(a, tMask), pv->a);
            po->b = _mm_and_ps(_mm_cmpneq_ps(b, tMask), pv->b);
            pIn = (const float*)((const char*)pIn + nStep);
            pOut += 8;
        } while (pOut < pVecEnd);
    }
    if (pOut < pEnd)
    {
        __m128 tMask = _mm_set_ss(g_0000000141F78F58);
        unsigned long long nStep = bVarying ? 4 : 0;
        do
        {
            __m128 v = _mm_load_ss(pIn);
            pIn = (const float*)((const char*)pIn + nStep);
            _mm_store_ss(pOut, _mm_and_ps(_mm_cmpneq_ss(_mm_and_ps(v, tMask), tMask), v));
            ++pOut;
        } while (pOut < pEnd);
    }
}
