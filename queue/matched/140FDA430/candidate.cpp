struct Stream_140FDA430
{
    unsigned char* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

struct Entry_140FDA430
{
    unsigned int nKey;                      // 0x00
    unsigned int nValue;                    // 0x04
};

struct Table_140FDA430
{
    char pad00[0x40];
    Entry_140FDA430* pEntries;              // 0x40
    unsigned int nEntries;                  // 0x48
};

// Maps every index in the input stream to its table value, clamping to the last entry; fails on an empty table.
// 0x0000000140FDA430
bool sub_0000000140FDA430(Table_140FDA430* pThis, const Stream_140FDA430* pIndices, Stream_140FDA430* pValues)
{
    Entry_140FDA430* pEntries = pThis->pEntries;
    unsigned int nEntries = pThis->nEntries;
    if (!pEntries || !nEntries)
        return false;
    for (unsigned int i = 0; i < pValues->nCount; ++i)
    {
        unsigned int nIndex = *(unsigned int*)(pIndices->pData + i * pIndices->nStride);
        nIndex = nEntries - 1 >= nIndex ? nIndex : nEntries - 1;
        *(unsigned int*)(pValues->pData + i * pValues->nStride) = pEntries[nIndex].nValue;
    }
    return true;
}
