// iblis: fp:fast
#include <emmintrin.h>

struct Floats_140FF6480
{
    float* pData;                           // 0x00
    unsigned int nCount;                    // 0x08

    Floats_140FF6480(float* p, unsigned int n) : pData(p), nCount(n) {}
};
struct Random_140FF6480
{
    void* pGenerator;                       // 0x00
    const unsigned int* pTable;             // 0x08
    unsigned int nTable;                    // 0x10

    void Fill(unsigned int nMethod, const Floats_140FF6480& tOut, unsigned int nOffset, unsigned int nCount);   // 0x0000000140FF6480
};
struct Context_140FDBB60
{
    char a00[0x88];
    Random_140FF6480* pRandom;              // 0x88
};
struct Points_140FDBB60
{
    float* pData;                           // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

extern const __m128 g_00000001415E6BF0;   // 0x00000001415E6BF0
extern const __m128 g_00000001415E6BC0;   // 0x00000001415E6BC0
extern const __m128 g_00000001415E6C60;   // 0x00000001415E6C60
extern const __m128 g_00000001415E6C50;   // 0x00000001415E6C50
extern __m128 g_0000000141C378F0;   // 0x0000000141C378F0
extern const __m128 g_00000001415E6E70;   // 0x00000001415E6E70
extern const __m128 g_00000001415E6E80;   // 0x00000001415E6E80
extern const __m128 g_00000001415E6E20;   // 0x00000001415E6E20

// The first of four equal constants, alone in a register.
inline __m128 FirstOf(const __m128& v) { return _mm_load_ss((const float*)&v); }

// The sine and cosine of an angle given in turns, from 0 to 1.
inline void SinCosTurns(const float& fTurn, float& fSin, float& fCos)
{
    const __m128 vAbsMask = g_00000001415E6BF0;
    const __m128& vB = g_0000000141C378F0;
    const __m128& vC = g_00000001415E6E70;
    const __m128& vP = g_00000001415E6E20;
    const __m128 t = _mm_load_ss(&fTurn);
    const __m128 u = _mm_add_ps(FirstOf(g_00000001415E6E80), t);
    const __m128 a = _mm_add_ss(_mm_mul_ss(_mm_and_ps(u, vAbsMask), FirstOf(g_0000000141C378F0)), FirstOf(g_00000001415E6E70));
    const __m128 s = _mm_mul_ss(u, a);
    __m128 x = _mm_sub_ss(t, g_00000001415E6BC0);
    x = _mm_sub_ss(x, _mm_and_ps(_mm_cmpnle_ss(x, g_00000001415E6C60), g_00000001415E6C50));
    const __m128 b = _mm_add_ss(_mm_mul_ss(_mm_and_ps(x, vAbsMask), vB), vC);
    const __m128 c = _mm_mul_ss(b, x);
    const __m128 s2 = _mm_add_ss(_mm_mul_ss(_mm_sub_ss(_mm_mul_ss(_mm_and_ps(s, vAbsMask), s), s), FirstOf(g_00000001415E6E20)), s);
    __m128 d = _mm_and_ps(c, vAbsMask);
    d = _mm_mul_ss(d, c);
    d = _mm_sub_ss(d, c);
    d = _mm_mul_ss(d, vP);
    d = _mm_add_ss(d, c);
    _mm_store_ss(&fSin, s2);
    _mm_store_ss(&fCos, d);
}

// Makes random points on a circle whose heights thin out towards the top, in blocks of 64.
// 0x0000000140FDBB60
bool sub_0000000140FDBB60(Context_140FDBB60* pContext, const Points_140FDBB60* pPoints)
{
    Random_140FF6480* const pRandom = pContext->pRandom;
    float* pFirst = pPoints->pData;
    float*& pOut = pFirst;
    const unsigned int nCount = pPoints->nCount;
    const unsigned int nStride = pPoints->nStride;
    unsigned int nLeft = nCount;
    while (nLeft != 0)
    {
        float aRandom[64 * 2];
        const unsigned int nBlock = nLeft > 64 ? 64 : nLeft;
        pRandom->Fill(2, Floats_140FF6480(aRandom, nBlock * 2), nCount - nLeft, nBlock);
        for (unsigned int i = 0; i < nBlock; ++i)
        {
            // Non-original empty loop: it keeps the compiler from unrolling this one.
            for (int nOnce = 1; nOnce < 2; ++nOnce) {}
            float fSin, fCos;
            SinCosTurns(aRandom[i * 2 + 1], fSin, fCos);
            pOut[0] = fSin;
            const float fUp = _mm_cvtss_f32(_mm_sqrt_ss(_mm_load_ss(&aRandom[i * 2])));
            pOut[2] = fCos;
            pOut[1] = 1.0f - fUp;
            pOut = (float*)((char*)pOut + nStride);
        }
        nLeft -= nBlock;
    }
    return true;
}
