void sub_0000000140805540(void* pData, int nId, int nSize);   // 0x0000000140805540

struct Table_141004060
{
    char pad00[0x48];
    unsigned char* pFlags;          // 0x48
};

struct Span_141004060
{
    const unsigned int* pData;      // 0x00
    unsigned long long nCount;      // 0x08

    Span_141004060() {}
};

struct Source_141004060
{
    char pad00[0x10];
    Table_141004060* pTable;        // 0x10
    Span_141004060 tIndices;        // 0x18
    int nIndex;                     // 0x28
};

struct Args_141004060
{
    char pad00[0x08];
    Source_141004060* pSource;      // 0x08
};

struct Output_141004060
{
    void* pData;                    // 0x00
    int nStride;                    // 0x08
    int nCount;                     // 0x0C
};

inline Span_141004060 GetIndices_141004060(const Source_141004060* pSource)
{
    return pSource->tIndices;
}

// Writes an all-ones mask for each entry whose flag byte has bit 4, zero otherwise: one value for the whole
// output when the source has a single index, else one per element.
// 0x0000000141004060
void sub_0000000141004060(Output_141004060* pThis, Args_141004060* pArgs)
{
    Source_141004060* pSource = pArgs->pSource;
    unsigned char* pFlags = pSource->pTable->pFlags;
    int nIndex = pSource->nIndex;
    if (nIndex >= 0)
    {
        sub_0000000140805540(pThis->pData, (pFlags[(unsigned int)nIndex] & 4) ? -1 : 0, pThis->nStride);
        return;
    }
    Span_141004060 tIndices = GetIndices_141004060(pSource);
    const unsigned int* pIndex = tIndices.pData;
    int* pOut = (int*)pThis->pData;
    unsigned int nSize = pThis->nCount ? pThis->nCount * pThis->nStride : 4;
    int* pEnd = (int*)((char*)pOut + nSize);
    for (; pOut < pEnd; ++pOut)
        *pOut = (pFlags[*pIndex++] & 4) ? -1 : 0;
}
