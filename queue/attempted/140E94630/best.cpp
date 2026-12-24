#include <intrin.h>

struct Offsets_140E94C90
{
    unsigned int a[12];
};

struct Source_140E94C90
{
    unsigned int n0;
    unsigned int nValue;            // 0x04
};

// For each source value, writes twelve 32-bit values: the value plus each of the twelve offsets. When the output is
// 8-byte aligned, the rows are written with SSE, streamed past the cache in 16-byte pieces.
// 0x0000000140E94630
void sub_0000000140E94630(Offsets_140E94C90** ppOffsets, const Source_140E94C90* pSource, unsigned int* pOut, unsigned int nCount)
{
    unsigned int* pEnd = pOut + nCount * 12;
    const Offsets_140E94C90* pTable = *ppOffsets;
    if (!((unsigned long long)pOut & 7))
    {
        __m128i tOffsets0 = _mm_castps_si128(_mm_loadu_ps(reinterpret_cast<const float*>(&pTable->a[0])));
        __m128i tOffsets1 = _mm_castps_si128(_mm_loadu_ps(reinterpret_cast<const float*>(&pTable->a[2])));
        __m128i tOffsets2 = _mm_castps_si128(_mm_loadu_ps(reinterpret_cast<const float*>(&pTable->a[6])));
        __m128i tOffsets3 = _mm_castps_si128(_mm_loadu_ps(reinterpret_cast<const float*>(&pTable->a[8])));
        unsigned int* pLast = pEnd - 12;

        __m128i tValue = _mm_set1_epi32(pSource->nValue);
        __m128 tFirst = _mm_castsi128_ps(_mm_add_epi32(tValue, tOffsets0));
        __m128 tMiddle0 = _mm_castsi128_ps(_mm_add_epi32(tValue, tOffsets1));
        __m128 tMiddle1 = _mm_castsi128_ps(_mm_add_epi32(tValue, tOffsets2));
        __m128 tLast = _mm_castsi128_ps(_mm_add_epi32(tValue, tOffsets3));
        float* pFloats = reinterpret_cast<float*>(pOut);
        _mm_store_ss(pFloats, tFirst);
        _mm_store_ss(pFloats + 1, _mm_shuffle_ps(tFirst, tFirst, 0x99));
        _mm_stream_ps(pFloats + 2, tMiddle0);
        _mm_stream_ps(pFloats + 6, tMiddle1);
        pOut += 10;
        ++pSource;

        for (; pOut < pLast; pOut += 12, ++pSource)
        {
            tValue = _mm_set1_epi32(pSource->nValue);
            tFirst = _mm_castsi128_ps(_mm_add_epi32(tValue, tOffsets0));
            tMiddle0 = _mm_castsi128_ps(_mm_add_epi32(tValue, tOffsets1));
            tMiddle1 = _mm_castsi128_ps(_mm_add_epi32(tValue, tOffsets2));
            pFloats = reinterpret_cast<float*>(pOut);
            _mm_stream_ps(pFloats, _mm_shuffle_ps(tLast, tFirst, 0x4E));
            _mm_stream_ps(pFloats + 4, tMiddle0);
            _mm_stream_ps(pFloats + 8, tMiddle1);
            tLast = _mm_castsi128_ps(_mm_add_epi32(tValue, tOffsets3));
        }

        pFloats = reinterpret_cast<float*>(pOut);
        _mm_store_ss(pFloats, _mm_shuffle_ps(tLast, tLast, 0xAA));
        _mm_store_ss(pFloats + 1, _mm_shuffle_ps(tLast, tLast, 0xFF));
        _mm_sfence();
        return;
    }

    if (pOut < pEnd)
    {
        const unsigned long long* pPairs = reinterpret_cast<const unsigned long long*>(pTable->a);
        unsigned long long q0 = pPairs[0];
        unsigned long long q1 = pPairs[1];
        unsigned long long q2 = pPairs[2];
        unsigned long long q3 = pPairs[3];
        unsigned long long q4 = pPairs[4];
        unsigned long long q5 = pPairs[5];
        do
        {
            unsigned long long nValue = pSource->nValue;
            unsigned long long nPair = (nValue << 32) | nValue;
            ++pSource;
            unsigned long long* pQuads = reinterpret_cast<unsigned long long*>(pOut);
            pQuads[0] = nPair + q0;
            pQuads[1] = nPair + q1;
            pQuads[2] = nPair + q2;
            pQuads[3] = nPair + q3;
            pQuads[4] = nPair + q4;
            pQuads[5] = nPair + q5;
            pOut += 12;
        } while (pOut < pEnd);
    }
}
