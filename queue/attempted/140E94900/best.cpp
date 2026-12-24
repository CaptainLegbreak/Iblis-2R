// Expands sorted entries into 16-bit indices: each entry writes its index plus the six offsets of a quad. An aligned
// destination is written four entries at a time with streaming stores.
#include <emmintrin.h>

struct Entry_140E94900
{
    unsigned int nKey;                      // 0x00
    unsigned int nIndex;                    // 0x04
};

struct Expander_140E94900
{
    const unsigned int* pOffsets;           // 0x00

    void Expand(const Entry_140E94900* pEntry, unsigned short* pTo, unsigned int nCount);
};

#define MAX_140E94900(a, b) ((a) > (b) ? (a) : (b))

inline unsigned int Pack_140E94900(unsigned int nLow, unsigned int nHigh)
{
    return nLow | (nHigh << 16);
}

// 0x0000000140E94900
void Expander_140E94900::Expand(const Entry_140E94900* pEntry, unsigned short* pTo, unsigned int nCount)
{
    unsigned short* pLast = pTo + nCount * 6;
    unsigned short* pEnd = pLast;
    if (((unsigned long long)pTo & 15) == 0)
    {
        const unsigned int* p = pOffsets;
        unsigned int nMax2 = MAX_140E94900(p[4], p[5]);
        unsigned int nMax1 = MAX_140E94900(p[2], p[3]);
        unsigned int nMax0 = MAX_140E94900(p[0], p[1]);
        nMax0 = MAX_140E94900(nMax0, nMax1);
        unsigned int nMax = MAX_140E94900(nMax0, nMax2);
        __m128i vBias = _mm_set1_epi32(nMax - 0x7FFF);
        __m128i v0123 = _mm_loadu_si128((const __m128i*)p);
        __m128i v2345 = _mm_loadu_si128((const __m128i*)(p + 2));
        __m128i v4501 = _mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(v2345), _mm_castsi128_ps(v0123), 0x4E));
        v0123 = _mm_sub_epi32(v0123, vBias);
        v2345 = _mm_sub_epi32(v2345, vBias);
        v4501 = _mm_sub_epi32(v4501, vBias);
        __m128i vOffsets0 = _mm_packs_epi32(v0123, v4501);
        __m128i vOffsets1 = _mm_packs_epi32(v2345, v0123);
        __m128i vOffsets2 = _mm_packs_epi32(v4501, v2345);
        pLast -= 24;
        for (; pTo <= pLast; pTo += 24)
        {
            __m128i vA = _mm_loadu_si128((const __m128i*)pEntry);
            __m128i vB = _mm_loadu_si128((const __m128i*)(pEntry + 2));
            pEntry += 4;
            vA = _mm_add_epi32(vA, vBias);
            __m128i v0 = _mm_shuffle_epi32(vA, 0x55);
            __m128i v1 = _mm_shuffle_epi32(vA, 0xFF);
            vB = _mm_add_epi32(vB, vBias);
            __m128i v2 = _mm_shuffle_epi32(vB, 0x55);
            __m128i v3 = _mm_shuffle_epi32(vB, 0xFF);
            __m128i vOut0 = _mm_packs_epi32(v0, _mm_unpacklo_epi64(v0, v1));
            __m128i vOut1 = _mm_packs_epi32(v1, v2);
            __m128i vOut2 = _mm_packs_epi32(_mm_unpacklo_epi64(v2, v3), v3);
            _mm_stream_si128((__m128i*)pTo, _mm_add_epi16(vOut0, vOffsets0));
            _mm_stream_si128((__m128i*)(pTo + 8), _mm_add_epi16(vOut1, vOffsets1));
            _mm_stream_si128((__m128i*)(pTo + 16), _mm_add_epi16(vOut2, vOffsets2));
        }
        _mm_sfence();
    }
    const unsigned int* q = pOffsets;
    unsigned int n0 = Pack_140E94900(q[0], q[1]);
    unsigned int n1 = Pack_140E94900(q[2], q[3]);
    unsigned int n2 = Pack_140E94900(q[4], q[5]);
    for (; pTo < pEnd; pTo += 6)
    {
        const unsigned int nIndex = (pEntry++)->nIndex;
        unsigned int nPair = Pack_140E94900(nIndex, nIndex);
        ((unsigned int*)pTo)[0] = nPair + n0;
        ((unsigned int*)pTo)[1] = nPair + n1;
        ((unsigned int*)pTo)[2] = nPair + n2;
    }
}
