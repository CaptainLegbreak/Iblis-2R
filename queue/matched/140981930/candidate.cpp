// Looks up a 16-bit value for an id in a table covering [first, first + count); 0 outside it.

struct sub_0000000140981930_Table
{
    char _unk0x00[0x18];
    unsigned int nFirst;                             // +0x18
    unsigned int nCount;                             // +0x1C
    unsigned short* pValues;                         // +0x20
};

// 0x0000000140981930
unsigned short sub_0000000140981930(sub_0000000140981930_Table* pTable, unsigned int nId)
{
    if (nId >= pTable->nFirst && nId < pTable->nFirst + pTable->nCount)
        return pTable->pValues[nId];
    return 0;
}
