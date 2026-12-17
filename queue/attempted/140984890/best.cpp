struct Slice_140984890
{
    char* pData;
    unsigned int nCount;
    unsigned int nStride;

    Slice_140984890() : pData(nullptr), nCount(0), nStride(0) {}
    Slice_140984890(char* pInData, unsigned int nInCount, unsigned int nInStride) : pData(pInData), nCount(nInCount), nStride(nInStride) {}
};

struct Entry_140984890
{
    char* pData;
    unsigned int nCount;
    unsigned int nStride;
    void* pUnused;
};

struct Base_140984890
{
    char aPad[0x28];
    Entry_140984890* pEntries;
};

struct Table_140984890
{
    Base_140984890* pBase;
    unsigned int nElemSize;
    unsigned int nCount;
};

extern unsigned int g_0000000141D38140;   // 0x0000000141D38140

static inline Slice_140984890 GetEntry_140984890(Base_140984890* pBase, unsigned int nIndex)
{
    Entry_140984890* pEntry = &pBase->pEntries[nIndex];
    if (pEntry->pData && pEntry->nStride - 1 > 2 && pEntry->nCount)
        return Slice_140984890(pEntry->pData, pEntry->nCount, pEntry->nStride);
    return Slice_140984890();
}

static inline Slice_140984890 Offset_140984890(const Slice_140984890& tSlice, const Table_140984890* pTable)
{
    if (tSlice.pData && tSlice.nCount)
        return Slice_140984890(tSlice.pData + tSlice.nStride * pTable->nElemSize, pTable->nCount, tSlice.nStride);
    return tSlice;
}

// 0x0000000140984890
Slice_140984890* sub_0000000140984890(Table_140984890* pTable, Slice_140984890* pOut, unsigned int nIndex)
{
    *pOut = Slice_140984890();
    if (!pTable->pBase || nIndex == g_0000000141D38140 || !pTable->nCount)
        return pOut;
    *pOut = GetEntry_140984890(pTable->pBase, nIndex);
    *pOut = Offset_140984890(*pOut, pTable);
    return pOut;
}
