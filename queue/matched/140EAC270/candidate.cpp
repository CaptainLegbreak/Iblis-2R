#include <emmintrin.h>

template <typename T>
struct Strided_140EAC270
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    __forceinline unsigned int CoveredBytes() const { return nStride != 0 ? nCount * nStride : (unsigned int)sizeof(T); }
};
struct Index_140EAC270
{
    unsigned short nList;                   // 0x00
    unsigned short nItem;                   // 0x02
};
struct Float2_140EAC270
{
    float x;
    float y;
};
typedef Strided_140EAC270<const float> List_140EAC270;
struct Lists_140EAC270
{
    const char* pData;                      // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    __forceinline const List_140EAC270* GetList(const Index_140EAC270& t) const
    {
        return (const List_140EAC270*)(pData + t.nList * nStride);
    }
    __forceinline const float* GetValue(const Index_140EAC270& t) const
    {
        const List_140EAC270* pList = GetList(t);
        return (const float*)((const char*)pList->pData + t.nItem * pList->nStride);
    }
};
struct Entry_140EAC270
{
    unsigned int nIndex[4];
};
struct Perm_140EAC270
{
    char unk0[8];
    unsigned char nB8;
    unsigned char nB9;
    unsigned char nB10;
};
struct Rows_140EAC270
{
    Float2_140EAC270 (*pRows)[4];           // 0x00
    unsigned int nCount;                    // 0x08
};
extern const Entry_140EAC270 g_00000001415E7090[8];   // 0x00000001415E7090
extern float g_0000000141F78F58;                       // 0x0000000141F78F58


static __forceinline __m128 FiniteAbs2(__m128 tInf, __m128 x)
{
    return _mm_and_ps(x, _mm_cmpneq_ss(_mm_and_ps(x, tInf), tInf));
}
// Writes four pairs per index, read from a table row permuted by the config entry.
// 0x0000000140EAC270
void sub_0000000140EAC270(const Perm_140EAC270* pPerm, const Strided_140EAC270<Float2_140EAC270>* pOut, const Strided_140EAC270<const Index_140EAC270>* pIndices, const Lists_140EAC270* pLists, const Rows_140EAC270* pRows)
{
    const unsigned int nMax = pRows->nCount - 1;
    const unsigned int nOutStride = pOut->nStride;
    Float2_140EAC270* pDest = pOut->pData;
    const unsigned int nStride = pIndices->nStride;
    const Index_140EAC270* pIndex = pIndices->pData;
    const Index_140EAC270* pEnd = (const Index_140EAC270*)((const char*)pIndex + pIndices->CoveredBytes());
    const Entry_140EAC270* pEntry = &g_00000001415E7090[pPerm->nB8 + (pPerm->nB9 + pPerm->nB10 * 2) * 2];
    const unsigned int n0 = pEntry->nIndex[0];
    const unsigned int n1 = pEntry->nIndex[1];
    const unsigned int n2 = pEntry->nIndex[2];
    const unsigned int n3 = pEntry->nIndex[3];
    for (; pIndex < pEnd; pIndex = (const Index_140EAC270*)((const char*)pIndex + nStride))
    {
        const float* pValue = pLists->GetValue(*pIndex);
        const __m128 tInf = _mm_set_ss(g_0000000141F78F58);
        __m128 x = _mm_load_ss(pValue);
        x = FiniteAbs2(tInf, x);
        x = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(x), 1), 1));
        unsigned int nRow = (unsigned int)_mm_cvttss_si32(x);
        if (nMax < nRow)
            nRow = nMax;
        const Float2_140EAC270* pRow = pRows->pRows[nRow];
        { Float2_140EAC270 v = pRow[n0]; pDest->x = v.x; pDest->y = v.y; }
        { Float2_140EAC270 v = pRow[n1]; ((Float2_140EAC270*)((char*)pDest + nOutStride))->x = v.x; ((Float2_140EAC270*)((char*)pDest + nOutStride))->y = v.y; }
        { Float2_140EAC270 v = pRow[n2]; ((Float2_140EAC270*)((char*)pDest + nOutStride * 2))->x = v.x; ((Float2_140EAC270*)((char*)pDest + nOutStride * 2))->y = v.y; }
        { Float2_140EAC270 v = pRow[n3]; ((Float2_140EAC270*)((char*)pDest + nOutStride * 3))->x = v.x; ((Float2_140EAC270*)((char*)pDest + nOutStride * 3))->y = v.y; }
        pDest = (Float2_140EAC270*)((char*)pDest + nOutStride * 4);
    }
}
