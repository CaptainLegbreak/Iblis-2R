#include <emmintrin.h>

struct Bases_140F186A0
{
    unsigned long long* pBases;             // 0x00, three 64-bit bases
};

// Fills nCount triples: each output triple is the three bases plus the second word of the matching input pair, the
// word repeated in both halves. With 16-byte aligned output it writes two triples at a time with streaming stores.
// 0x0000000140F186A0
void sub_0000000140F186A0(Bases_140F186A0* pThis, const unsigned int* pPairs, unsigned long long* pOut, int nCount)
{
    unsigned long long* pEnd = (unsigned long long*)((unsigned int*)pOut + (unsigned int)(nCount * 6));
    if (((unsigned long long)pOut & 0xF) == 0)
    {
        const unsigned long long* pBases = pThis->pBases;
        unsigned long long* pLast = pEnd - 6;
        __m128i tLow = _mm_loadu_si128((const __m128i*)pBases);
        __m128i tHigh = _mm_loadu_si128((const __m128i*)(pBases + 1));
        __m128i tMiddle = _mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(tHigh), _mm_castsi128_ps(tLow), 0x4E));
        for (; pOut <= pLast; pOut += 6)
        {
            __m128i tPairs = _mm_loadu_si128((const __m128i*)pPairs);
            pPairs += 4;
            _mm_stream_si128((__m128i*)pOut, _mm_add_epi32(_mm_shuffle_epi32(tPairs, 0x55), tLow));
            _mm_stream_si128((__m128i*)(pOut + 2), _mm_add_epi32(_mm_shuffle_epi32(tPairs, 0xF5), tMiddle));
            _mm_stream_si128((__m128i*)(pOut + 4), _mm_add_epi32(_mm_shuffle_epi32(tPairs, 0xFF), tHigh));
        }
        _mm_sfence();
    }
    const unsigned long long* pBases = pThis->pBases;
    if (pOut < pEnd)
    {
        unsigned long long nBase0 = pBases[0];
        unsigned long long nBase1 = pBases[1];
        unsigned long long nBase2 = pBases[2];
        const unsigned int* pWord = pPairs + 1;
        do
        {
            unsigned long long nWord = *pWord;
            pWord += 2;
            nWord = (nWord << 32) | nWord;
            pOut[0] = nBase0 + nWord;
            pOut[1] = nBase1 + nWord;
            pOut[2] = nBase2 + nWord;
            pOut += 3;
        } while (pOut < pEnd);
    }
}
