union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};
extern "C" __m128 _mm_set_ss(float a);
extern "C" int _mm_cvt_ss2si(__m128 a);

extern "C" double fabs(double);
#pragma intrinsic(fabs)

// 0x00000001400C7050
__declspec(noinline) float sub_00000001400C7050(float f)
{
    return (float)fabs(f);
}

static inline int CeilToInt_141073E70(float f)
{
    return -(_mm_cvt_ss2si(_mm_set_ss(-0.5f - (f + f))) >> 1);
}

// A strided view over packed elements: the first element, how many there are and the distance between them.
struct View_141073E70
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

// Three floats stored as their raw bits; they are read into SSE registers with movd.
struct Source_141073E70
{
    unsigned int nX;                        // 0x00
    unsigned int nY;                        // 0x04
    unsigned int nZ;                        // 0x08
};

union __declspec(intrin_type) __declspec(align(16)) __m128i
{
    char m128i_i8[16];
};
extern "C" __m128i _mm_cvtsi32_si128(int a);
extern "C" __m128 _mm_castsi128_ps(__m128i a);
extern "C" float _mm_cvtss_f32(__m128 a);

static inline float AsFloat_141073E70(unsigned int nBits)
{
    return _mm_cvtss_f32(_mm_castsi128_ps(_mm_cvtsi32_si128((int)nBits)));
}

struct Dest_141073E70
{
    int nLevel;                             // 0x00
    float fU;                               // 0x04
    float fV;                               // 0x08
};

// Converts each source triple into a level in -3..3 and two coordinates moved from -1..1 into 0..1.
// 0x0000000141073E70
void sub_0000000141073E70(View_141073E70* pDest, View_141073E70* pSource)
{
    char* pOut = pDest->pData;
    char* pEnd = pOut + (pDest->nStride ? pDest->nStride * pDest->nCount : 0xC);
    char* pIn = pSource->pData;
    for (; pOut < pEnd; pIn += pSource->nStride, pOut += pDest->nStride)
    {
        Source_141073E70* pSrc = (Source_141073E70*)pIn;
        Dest_141073E70* pDst = (Dest_141073E70*)pOut;
        pDst->fU = AsFloat_141073E70(pSrc->nX) * 0.5f + 0.5f;
        pDst->fV = AsFloat_141073E70(pSrc->nY) * 0.5f + 0.5f;
        float fScaled = AsFloat_141073E70(pSrc->nZ) * 3.0f;
        int nLevel = CeilToInt_141073E70(sub_00000001400C7050(fScaled));
        nLevel = (int)((float)nLevel * (fScaled < 0.0f ? -1.0f : 1.0f));
        if (nLevel < -3)
            nLevel = -3;
        else if (nLevel > 3)
            nLevel = 3;
        pDst->nLevel = nLevel;
    }
}
