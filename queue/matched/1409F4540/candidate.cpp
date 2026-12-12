// Looks up a 16-bit value for an id in a table covering [first, first + count); 0 outside it.

struct sub_00000001409F4540_Table
{
    char _unk0x00[0x18];
    unsigned int nFirst;                             // +0x18
    unsigned int nCount;                             // +0x1C
    unsigned short* pValues;                         // +0x20
};

// 0x00000001409F4540
unsigned short sub_00000001409F4540(sub_00000001409F4540_Table* pTable, unsigned int nId)
{
    if (nId >= pTable->nFirst && nId < pTable->nFirst + pTable->nCount)
        return pTable->pValues[nId];
    return 0;
}
