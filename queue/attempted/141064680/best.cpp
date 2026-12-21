// 0x0000000141064680  blends three weighted 4-float rows per output: a row index below the table's count reads the
// table, a higher one reads an output already written (index minus the count); the weighted rows are summed.

#include <xmmintrin.h>

struct RowTable_141064680
{
    const char* pData;          // 0x00
    unsigned int nCount;        // 0x08
    unsigned int nStride;       // 0x0C
};

struct Influence_141064680
{
    unsigned int anRow[3];      // 0x00
    float afWeight[3];          // 0x0C
};

// 0x0000000141064680
void sub_0000000141064680(const RowTable_141064680* pTable, __m128* pOut, unsigned int nCount, const Influence_141064680* pInfluences)
{
    __m128* pDest = pOut;
    for (unsigned long long n = nCount; n; --n, ++pInfluences, ++pDest)
    {
        __m128 vSum = _mm_setzero_ps();
        const unsigned int* pRow = pInfluences->anRow;
        for (unsigned long long k = 3; k; --k, ++pRow)
        {
            float fWeight = pRow[3];
            unsigned int nRow = pRow[0];
            const float* pSource = nRow < pTable->nCount
                ? (const float*)(pTable->pData + nRow * pTable->nStride)
                : (const float*)&pOut[nRow - pTable->nCount];
            __m128 v;
            v.m128_f32[0] = fWeight * pSource[0];
            v.m128_f32[1] = fWeight * pSource[1];
            v.m128_f32[2] = fWeight * pSource[2];
            v.m128_f32[3] = fWeight * pSource[3];
            vSum = _mm_add_ps(vSum, v);
        }
        *pDest = vSum;
    }
}
