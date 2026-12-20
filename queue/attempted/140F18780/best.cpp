// Offsets points: each output point (three ints) is the offset plus the second int of an 8-byte source entry, in
// all three components. A 16-byte aligned destination takes four points per step with streaming stores.
#include <emmintrin.h>

// 0x0000000140F18780
void sub_0000000140F18780(const int** ppOffset, const int* pSource, int* pDest, unsigned int nCount)
{
    int* pEnd = pDest + nCount * 3;
    int* pBlocksEnd = pEnd;
    if (((unsigned long long)pDest & 0xF) == 0)
    {
        const int* pOffset = *ppOffset;
        __m128 tZ = _mm_and_ps(_mm_load_ss((const float*)&pOffset[2]), _mm_castsi128_ps(_mm_set_epi32(0, 0, 0, -1)));
        __m128 tXYZ = _mm_movelh_ps(_mm_loadl_pi(_mm_setzero_ps(), (const __m64*)pOffset), tZ);
        __m128 tOffset0 = _mm_shuffle_ps(tXYZ, tXYZ, _MM_SHUFFLE(0, 2, 1, 0));
        __m128 tOffset1 = _mm_shuffle_ps(tOffset0, tOffset0, _MM_SHUFFLE(1, 0, 2, 1));
        __m128 tOffset2 = _mm_shuffle_ps(tOffset0, tOffset0, _MM_SHUFFLE(2, 1, 0, 2));
        pBlocksEnd -= 12;
        for (; pDest <= pBlocksEnd; pDest += 12)
        {
            __m128 tFirst = _mm_loadu_ps((const float*)pSource);
            __m128 tSecond = _mm_loadu_ps((const float*)(pSource + 4));
            __m128 tValue0 = _mm_shuffle_ps(tFirst, tFirst, _MM_SHUFFLE(3, 1, 1, 1));
            __m128 tMixed = _mm_shuffle_ps(tSecond, tFirst, _MM_SHUFFLE(3, 2, 1, 0));
            __m128 tValue1 = _mm_shuffle_ps(tMixed, tMixed, _MM_SHUFFLE(1, 1, 3, 3));
            __m128 tValue2 = _mm_shuffle_ps(tSecond, tSecond, _MM_SHUFFLE(3, 3, 3, 1));
            _mm_stream_ps((float*)pDest, _mm_castsi128_ps(_mm_add_epi32(_mm_castps_si128(tValue0), _mm_castps_si128(tOffset0))));
            pSource += 8;
            _mm_stream_ps((float*)(pDest + 4), _mm_castsi128_ps(_mm_add_epi32(_mm_castps_si128(tValue1), _mm_castps_si128(tOffset1))));
            _mm_stream_ps((float*)(pDest + 8), _mm_castsi128_ps(_mm_add_epi32(_mm_castps_si128(tValue2), _mm_castps_si128(tOffset2))));
        }
        _mm_sfence();
    }

    const int* pOffset = *ppOffset;
    if (pDest < pEnd)
    {
        int nX = pOffset[0];
        int nY = pOffset[1];
        int nZ = pOffset[2];
        do
        {
            int nValue = pSource[1];
            pDest[0] = nValue + nX;
            pDest[1] = nValue + nY;
            pDest[2] = nValue + nZ;
            pDest += 3;
            pSource += 2;
        } while (pDest < pEnd);
    }
}
