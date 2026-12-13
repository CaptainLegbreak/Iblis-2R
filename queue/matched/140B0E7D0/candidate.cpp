// Looks up a 16-bit value for the current index in a table covering [first, end); 0xFFFF outside it.

struct sub_0000000140B0E7D0_Table
{
    char _unk0x00[0x0C];
    int nIndex;                                      // +0x0C
    int nFirst;                                      // +0x10
    int nEnd;                                        // +0x14
    unsigned short* pValues;                         // +0x18
};

// 0x0000000140B0E7D0
unsigned short sub_0000000140B0E7D0(sub_0000000140B0E7D0_Table* pTable)
{
    int nIndex = pTable->nIndex;
    if (nIndex >= pTable->nFirst && nIndex < pTable->nEnd)
        return pTable->pValues[nIndex];
    return 0xFFFF;
}
