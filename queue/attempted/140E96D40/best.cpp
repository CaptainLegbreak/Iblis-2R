// Gives every entry its interleaved index: entry i of row j gets nBase + i * nRows + j; rows after the first copy row 0's keys.
#include <emmintrin.h>

struct Entry_140E96D40
{
    unsigned int nKey;                      // 0x00
    unsigned int nIndex;                    // 0x04
};

struct Entries_140E96D40
{
    Entry_140E96D40* pData;                 // 0x00

    void FillRows(unsigned long long nCount, unsigned int nRows, unsigned int nBase);
};

// 0x0000000140E96D40
void Entries_140E96D40::FillRows(unsigned long long nCount, unsigned int nRows, unsigned int nBase)
{
    Entry_140E96D40* pEntry = pData;
    unsigned int i = 0;
    __m128i vStep = _mm_set1_epi32(nRows * 4);
    __m128i vOffsets = _mm_set_epi32(nRows * 3, nRows * 2, nRows, 0);
    Entry_140E96D40* pEnd = pData + nCount;
    Entry_140E96D40* pLast = pEnd - 4;
    __m128i vIndex = _mm_sub_epi32(_mm_add_epi32(_mm_set1_epi32(nBase), vOffsets), vStep);
    for (; pEntry <= pLast; pEntry += 4, i += 4)
    {
        vIndex = _mm_add_epi32(vIndex, vStep);
        __m128 vKeys = _mm_shuffle_ps(_mm_load_ps((const float*)pEntry), _mm_load_ps((const float*)(pEntry + 2)), 0x88);
        _mm_store_ps((float*)pEntry, _mm_unpacklo_ps(vKeys, _mm_castsi128_ps(vIndex)));
        _mm_store_ps((float*)(pEntry + 2), _mm_unpackhi_ps(vKeys, _mm_castsi128_ps(vIndex)));
    }
    for (; pEntry < pEnd; ++pEntry, ++i)
        pEntry->nIndex = i * nRows + nBase;

    for (unsigned int nRow = 1; nRow < nRows; ++nRow)
    {
        const Entry_140E96D40* pFrom = pData;
        unsigned int nStart = nCount * nRow;
        Entry_140E96D40* pTo = pData + nStart;
        unsigned int n = 0;
        __m128i vRow = _mm_sub_epi32(_mm_add_epi32(_mm_set1_epi32(nBase + nRow), vOffsets), vStep);
        Entry_140E96D40* pRowEnd = pData + nStart + nCount;
        Entry_140E96D40* pRowLast = pRowEnd - 4;
        for (; pTo <= pRowLast; pTo += 4, pFrom += 4, n += 4)
        {
            vRow = _mm_add_epi32(vRow, vStep);
            __m128 vKeys = _mm_shuffle_ps(_mm_load_ps((const float*)pFrom), _mm_load_ps((const float*)(pFrom + 2)), 0x88);
            _mm_store_ps((float*)pTo, _mm_unpacklo_ps(vKeys, _mm_castsi128_ps(vRow)));
            _mm_store_ps((float*)(pTo + 2), _mm_unpackhi_ps(vKeys, _mm_castsi128_ps(vRow)));
        }
        for (; pTo < pRowEnd; ++pTo, ++pFrom, ++n)
        {
            pTo->nKey = pFrom->nKey;
            pTo->nIndex = n * nRows + nRow + nBase;
        }
    }
}
