// Writes six corner values per selected element into a strided output stream: picks a rectangle from a table by
// a float index read from the source stream (made finite and non-negative, clamped to the last entry).
#include <emmintrin.h>

extern float g_0000000142068548;   // 0x0000000142068548

struct Stream_140F1CBB0
{
    unsigned char* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

struct Cursor_140F1CBB0
{
    unsigned char* pData;
    unsigned int nStride;

    Cursor_140F1CBB0(unsigned char* pDataIn, unsigned int nStrideIn) : pData(pDataIn), nStride(nStrideIn) {}
};

struct Rect_140F1CBB0
{
    unsigned short aValue[8];
};

struct Table_140F1CBB0
{
    Rect_140F1CBB0* pData;                  // 0x00
    unsigned int nCount;                    // 0x08
};

struct Pair_140F1CBB0
{
    unsigned short a;
    unsigned short b;
};

inline int FiniteAbs_140F1CBB0(const float* pValue, __m128 vMax)
{
    __m128 v = _mm_load_ss(pValue);
    __m128 tInf = _mm_load_ss(&g_0000000142068548);
    __m128 tFinite = _mm_cmpneq_ss(_mm_and_ps(tInf, v), tInf);
    __m128 tAbs = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v), 1), 1));
    return _mm_cvttss_si32(_mm_min_ss(_mm_and_ps(tFinite, tAbs), vMax));
}

// 0x0000000140F1CBB0
void sub_0000000140F1CBB0(Stream_140F1CBB0* pOut, Stream_140F1CBB0* pIndex, Stream_140F1CBB0* pMask, Table_140F1CBB0* pTable, unsigned char nAll)
{
    nAll = 0xFF;
    unsigned char* pIndexData = pIndex->pData;
    Cursor_140F1CBB0 tMask = (pMask->pData && pMask->nCount) ? Cursor_140F1CBB0(pMask->pData, pMask->nStride) : Cursor_140F1CBB0(&nAll, 0);
    unsigned int nIndexStride = pIndex->nStride;
    unsigned char* pWrite = pOut->pData;
    unsigned int nStride = pOut->nStride;
    __m128 vMax = _mm_set_ss((float)(pTable->nCount - 1));
    unsigned char* pEnd = pWrite + nStride * pOut->nCount;
    while (pWrite < pEnd)
    {
        if (*tMask.pData)
        {
            unsigned int nIndex = (unsigned int)FiniteAbs_140F1CBB0((const float*)pIndexData, vMax);
            Rect_140F1CBB0* pRect = &pTable->pData[nIndex];
            *(unsigned int*)pWrite = *(unsigned int*)&pRect->aValue[4];
            pWrite += nStride;
            *(unsigned int*)pWrite = *(unsigned int*)&pRect->aValue[4];
            pWrite += nStride;
            *(unsigned int*)pWrite = *(unsigned int*)&pRect->aValue[0];
            pWrite += nStride;
            *(unsigned int*)pWrite = *(unsigned int*)&pRect->aValue[0];
            pWrite += nStride;
            Pair_140F1CBB0 tFirst = { pRect->aValue[0], pRect->aValue[5] };
            *(Pair_140F1CBB0*)pWrite = tFirst;
            pWrite += nStride;
            Pair_140F1CBB0 tSecond = { pRect->aValue[4], pRect->aValue[1] };
            *(Pair_140F1CBB0*)pWrite = tSecond;
            pWrite += nStride;
        }
        tMask.pData += tMask.nStride;
        pIndexData += nIndexStride;
    }
}
