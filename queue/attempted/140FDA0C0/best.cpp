struct Strided_140FDA0C0
{
    char* pData;                // 0x00
    unsigned int nCount;        // 0x08
    unsigned int nStride;       // 0x0C
};

struct Table_140FDA0C0
{
    char aUnknown00[0x10];
    int nSizeAndFlags;          // 0x10
    int nUnknown14;             // 0x14
    void* pUnknown18;           // 0x18
    signed char* pHeap;         // 0x20 (inline storage when nSizeAndFlags >= 0)

    const signed char* Data() const
    {
        return nSizeAndFlags >= 0 ? reinterpret_cast<const signed char*>(&pHeap) : pHeap;
    }
    unsigned int Size() const { return nSizeAndFlags & 0x3FFFFFFF; }
};

struct Lookup_140FDA0C0
{
    char aUnknown00[0x18];
    Table_140FDA0C0* pTable;    // 0x18

    bool Map(const Strided_140FDA0C0* pIn, Strided_140FDA0C0* pOut) const;
};

// 0x0000000140FDA0C0
bool Lookup_140FDA0C0::Map(const Strided_140FDA0C0* pIn, Strided_140FDA0C0* pOut) const
{
    if (!pTable)
        return false;
    const signed char* pData = pTable->Data();
    unsigned int nSize = pTable->Size();
    if (!pData)
        return false;
    for (unsigned int i = 0; i < pOut->nCount; ++i)
    {
        unsigned int nIndex = *reinterpret_cast<const unsigned int*>(pIn->pData + i * pIn->nStride);
        *reinterpret_cast<int*>(pOut->pData + i * pOut->nStride) = pData[nSize >= nIndex ? nIndex : nSize];
    }
    return true;
}
