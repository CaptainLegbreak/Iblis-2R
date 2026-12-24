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

// For each source value, writes three 16-bit values: the value plus each of the first three offsets. When the output
// is 16-byte aligned, eight sources at a time are converted with SSE and streamed past the cache.
// 0x0000000140E94AD0
void sub_0000000140E94AD0(Offsets_140E94C90** ppOffsets, const Source_140E94C90* pSource, unsigned short* pOut, unsigned int nCount)
{
    unsigned short* pEnd = pOut + nCount * 3;
    unsigned short* pLast = pEnd - 24;
    if (!((unsigned long long)pOut & 0xF))
    {
        const Offsets_140E94C90* pTable = *ppOffsets;
        __m128 tOffsets0 = _mm_castsi128_ps(_mm_setr_epi16((short)pTable->a[0], (short)pTable->a[1], (short)pTable->a[2],
            (short)pTable->a[0], (short)pTable->a[1], (short)pTable->a[2], (short)pTable->a[0], (short)pTable->a[1]));
        __m128 tOffsets1 = _mm_shuffle_ps(tOffsets0, tOffsets0, 0x49);
        __m128 tOffsets2 = _mm_shuffle_ps(tOffsets0, tOffsets0, 0x92);
        for (; pOut <= pLast; pOut += 24, pSource += 8)
        {
            const float* pIn = reinterpret_cast<const float*>(pSource);
            __m128 tIn0 = _mm_loadu_ps(pIn);
            __m128 tIn1 = _mm_loadu_ps(pIn + 4);
            __m128 tIn2 = _mm_loadu_ps(pIn + 8);
            __m128 tIn3 = _mm_loadu_ps(pIn + 12);

            __m128 tA = _mm_shuffle_ps(tIn0, tIn0, 0xD5);
            __m128 tE = _mm_shuffle_ps(tIn1, tIn0, 0xE4);
            __m128 tB = _mm_shuffle_ps(tIn1, tIn1, 0xFD);
            __m128 tC = _mm_shuffle_ps(tIn2, tIn2, 0xD5);
            __m128 tF = _mm_shuffle_ps(tIn3, tIn2, 0xE4);
            __m128 tD = _mm_shuffle_ps(tIn3, tIn3, 0xFD);
            tE = _mm_shuffle_ps(tE, tE, 0x5F);
            tF = _mm_shuffle_ps(tF, tF, 0x5F);

            __m128 tOut0 = _mm_or_ps(_mm_shuffle_ps(tA, tE, 0x88), _mm_castsi128_ps(_mm_slli_epi32(_mm_castps_si128(_mm_shuffle_ps(tA, tE, 0xDD)), 16)));
            __m128 tOut1 = _mm_or_ps(_mm_shuffle_ps(tB, tC, 0x88), _mm_castsi128_ps(_mm_slli_epi32(_mm_castps_si128(_mm_shuffle_ps(tB, tC, 0xDD)), 16)));
            __m128 tOut2 = _mm_or_ps(_mm_shuffle_ps(tF, tD, 0x88), _mm_castsi128_ps(_mm_slli_epi32(_mm_castps_si128(_mm_shuffle_ps(tF, tD, 0xDD)), 16)));

            float* pStream = reinterpret_cast<float*>(pOut);
            _mm_stream_ps(pStream, _mm_castsi128_ps(_mm_add_epi16(_mm_castps_si128(tOut0), _mm_castps_si128(tOffsets0))));
            _mm_stream_ps(pStream + 4, _mm_castsi128_ps(_mm_add_epi16(_mm_castps_si128(tOut1), _mm_castps_si128(tOffsets1))));
            _mm_stream_ps(pStream + 8, _mm_castsi128_ps(_mm_add_epi16(_mm_castps_si128(tOut2), _mm_castps_si128(tOffsets2))));
        }
        _mm_sfence();
    }

    const Offsets_140E94C90* pTable = *ppOffsets;
    if (pOut < pEnd)
    {
        unsigned int nOffset0 = pTable->a[0];
        unsigned int nOffset1 = pTable->a[1];
        unsigned int nOffset2 = pTable->a[2];
        do
        {
        unsigned int nValue = pSource->nValue;
        ++pSource;
        pOut[0] = (unsigned short)(nOffset0 + nValue);
        pOut[1] = (unsigned short)(nOffset1 + nValue);
        pOut[2] = (unsigned short)(nOffset2 + nValue);
        pOut += 3;
        } while (pOut < pEnd);
    }
}
