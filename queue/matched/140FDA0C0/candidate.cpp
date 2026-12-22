struct Stream_140FDA0C0
{
    unsigned char* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

// A run of bytes: up to a small count they lie behind the header, otherwise the header holds a pointer to them (the
// top bit of the count tells).
struct Bytes_140FDA0C0
{
    char pad00[0x10];
    int nCount;
    char pad14[0x0C];
    signed char* pData;                     // 0x20

    const signed char* GetData() const { const signed char* p = reinterpret_cast<const signed char*>(&pData);
        if (nCount < 0)
            p = pData;
        return p; }
    unsigned int GetCount() const { return *const_cast<const volatile int*>(&nCount) & 0x3FFFFFFF; }
};

struct Table_140FDA0C0
{
    char pad00[0x18];
    const Bytes_140FDA0C0* pBytes;          // 0x18
};

// Maps every index in the input stream to its table value, clamping to the last entry; fails without a table.
// 0x0000000140FDA0C0
bool sub_0000000140FDA0C0(Table_140FDA0C0* pThis, const Stream_140FDA0C0* pIndices, Stream_140FDA0C0* pValues)
{
    const Bytes_140FDA0C0* pBytes = pThis->pBytes;
    if (!pBytes)
        return false;
    const signed char* pData = pBytes->GetData();
    unsigned int nLast = pBytes->GetCount();
    if (!pData)
        return false;
    for (unsigned int i = 0; i < pValues->nCount; ++i)
    {
        unsigned int nIndex = *(unsigned int*)(pIndices->pData + i * pIndices->nStride);
        nIndex = nLast >= nIndex ? nIndex : nLast;
        *(int*)(pValues->pData + i * pValues->nStride) = pData[nIndex];
    }
    return true;
}
