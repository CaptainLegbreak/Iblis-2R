#include <emmintrin.h>

extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

extern const char g_0000000141756F50[];   // 0x0000000141756F50

// A reference-counted block with its payload stored inline after the header, aligned to 16 bytes.
struct Block_1410C0580
{
    const void* pVtbl;                      // 0x00
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
    char* pPayload;                         // 0x10
    unsigned int nSize;                     // 0x18
};

struct Ref_1410C0580
{
    Block_1410C0580* pBlock;
};

struct Extent_1410BFFD0
{
    unsigned int nWidth;                    // 0x00
    unsigned int nHeight;                   // 0x04
    unsigned int nDepth;                    // 0x08
};

extern const __m128 g_00000001416CEB60;   // 0x00000001416CEB60

inline __m128 SwapRedBlue(__m128 t) { return _mm_shuffle_ps(t, t, _MM_SHUFFLE(3, 0, 1, 2)); }

// Turns byte pixels into float ones, red and blue exchanged.
__forceinline void Convert(const unsigned char* pFrom, float* pTo, unsigned int nPixels)
{
    float* const pEnd = pTo + nPixels * 4ull;
    for (; pTo <= pEnd - 16; pTo += 16, pFrom += 16)
    {
        const __m128i tZero = _mm_setzero_si128();
        const __m128 tScale = g_00000001416CEB60;
        const __m128i tBytes = _mm_loadu_si128(reinterpret_cast<const __m128i*>(pFrom));
        const __m128i tLow = _mm_unpacklo_epi8(tBytes, tZero);
        const __m128i tHigh = _mm_unpackhi_epi8(tBytes, tZero);
        const __m128 t0 = _mm_mul_ps(_mm_cvtepi32_ps(_mm_unpacklo_epi16(tLow, tZero)), tScale);
        const __m128 t1 = _mm_mul_ps(_mm_cvtepi32_ps(_mm_unpackhi_epi16(tLow, tZero)), tScale);
        const __m128 t2 = _mm_mul_ps(_mm_cvtepi32_ps(_mm_unpacklo_epi16(tHigh, tZero)), tScale);
        const __m128 t3 = _mm_mul_ps(_mm_cvtepi32_ps(_mm_unpackhi_epi16(tHigh, tZero)), tScale);
        _mm_storeu_ps(pTo, SwapRedBlue(t0));
        _mm_storeu_ps(pTo + 4, SwapRedBlue(t1));
        _mm_storeu_ps(pTo + 8, SwapRedBlue(t2));
        _mm_storeu_ps(pTo + 12, SwapRedBlue(t3));
    }
    for (; pTo < pEnd; pTo += 4, pFrom += 4)
    {
        const float fScale = 1.0f / 255.0f;
        const __m128 t = _mm_setr_ps(pFrom[0] * fScale, pFrom[1] * fScale, pFrom[2] * fScale, pFrom[3] * fScale);
        _mm_storeu_ps(pTo, SwapRedBlue(t));
    }
}

// Makes a block of float pixels from one of byte pixels; empty when there is no memory.
// 0x00000001410BFDF0
Ref_1410C0580* sub_00000001410BFDF0(Ref_1410C0580* pResult, Ref_1410C0580* pFrom, const Extent_1410BFFD0* pExtent)
{
    const unsigned int nPixels = pExtent->nWidth * (pExtent->nDepth * pExtent->nHeight);
    const unsigned int nSize = nPixels * 16;
    const unsigned long long nBytes = (unsigned int)(nSize + 0x2F);
    Block_1410C0580* pBlock;
    if (g_0000000141DE7268)
        pBlock = (Block_1410C0580*)g_0000000141DE7268(nBytes, 8, 0);
    else
        pBlock = (Block_1410C0580*)sub_00000001407E2F70(nBytes, 8, 0);
    if (!pBlock)
    {
        pResult->pBlock = nullptr;
        return pResult;
    }
    pBlock->nUses = 0;
    pBlock->nWeaks = 0;
    pBlock->pVtbl = g_0000000141756F50;
    pBlock->pPayload = (char*)(((unsigned long long)pBlock + 0x2F) & ~0xFull);
    pBlock->nSize = nSize;
    _InterlockedIncrement(&pBlock->nUses);
    Convert((const unsigned char*)pFrom->pBlock->pPayload, (float*)pBlock->pPayload, nPixels);
    pResult->pBlock = pBlock;
    return pResult;
}
