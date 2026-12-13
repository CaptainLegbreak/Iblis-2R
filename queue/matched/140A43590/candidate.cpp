// Writes nCount 16-byte entries into the table's data, starting at the slot of entry nIndex plus nOffset: each takes a
// source's 64-bit value and its two dwords divided by 16.
struct Range_140A43590
{
    unsigned int nStart;   // 0x00
    unsigned int n4;
};

struct Entry_140A43590
{
    unsigned long long nValue;   // 0x00
    unsigned int nFirst;         // 0x08
    unsigned int nSecond;        // 0x0C
};

struct Table_140A43590
{
    void* p0;
    Entry_140A43590* pEntries;   // 0x08
    void* p10;
    Range_140A43590* pRanges;    // 0x18
};

struct Source_140A43590
{
    void* p0;
    unsigned long long nValue;   // 0x08
    unsigned int nFirst;         // 0x10
    unsigned int nSecond;        // 0x14
};

// 0x0000000140A43590
void sub_0000000140A43590(void* pUnused, Table_140A43590* pTable, unsigned int nIndex, int nOffset, unsigned int nCount,
                          Source_140A43590** ppSources)
{
    Entry_140A43590* pEntry = &pTable->pEntries[(unsigned int)(pTable->pRanges[nIndex].nStart + nOffset)];
    for (unsigned int i = 0; i < nCount; ++i)
    {
        Source_140A43590* pSource = ppSources[i];
        pEntry[i].nValue = pSource->nValue;
        pEntry[i].nFirst = pSource->nFirst >> 4;
        pEntry[i].nSecond = pSource->nSecond >> 4;
    }
}
