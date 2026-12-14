extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

typedef union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; } __m128;
extern "C" __m128 _mm_loadu_ps(const float* pSource);
extern "C" void _mm_storeu_ps(float* pDest, __m128 tValue);

struct Source_1410881B0
{
    const float* pData;                     // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

// Fills pDest with nCount 16-byte values: a straight copy when the source is packed, else its first value repeated.
// 0x00000001410881B0
void sub_00000001410881B0(char* pDest, const Source_1410881B0* pSource)
{
    if (pSource->nStride == 0x10)
    {
        memcpy(pDest, pSource->pData, pSource->nCount << 4);
        return;
    }
    __m128 tValue = _mm_loadu_ps(pSource->pData);
    char* pEnd = pDest + (pSource->nCount << 4);
    char* pLimit = pEnd - 0x40;
    if (((unsigned long long)pDest & 0xF) == 0)
    {
        for (; pDest <= pLimit; pDest += 0x40)
        {
            _mm_storeu_ps((float*)pDest, tValue);
            _mm_storeu_ps((float*)(pDest + 0x10), tValue);
            _mm_storeu_ps((float*)(pDest + 0x20), tValue);
            _mm_storeu_ps((float*)(pDest + 0x30), tValue);
        }
        for (; pDest < pEnd; pDest += 0x10)
            _mm_storeu_ps((float*)pDest, tValue);
    }
    else
    {
        for (; pDest < pEnd; pDest += 0x10)
            _mm_storeu_ps((float*)pDest, tValue);
    }
}
