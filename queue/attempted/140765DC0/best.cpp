// 0x0000000140765DC0: resolves a handle (table in the top 16 bits, generation in bits 32-47, slot in the low 32)
// to its entry's value, or to the shared default value when the handle is stale or out of range.

struct Value_140765DC0
{
    char aData[0x60];
};

struct Entry_140765DC0
{
    char pad00[0x28];
    Value_140765DC0 tValue;                 // 0x28
    int nIndex;                             // 0x88
    int pad8C;
    unsigned short nGeneration;             // 0x90
    char pad92[0x0E];
};

struct Table_140765DC0
{
    char pad000[0x628];
    Entry_140765DC0* pEntries;              // 0x628
    int nCapacity;                          // 0x630
    int nCount;                             // 0x634
};

extern Table_140765DC0** g_00000001419966F8;   // 0x00000001419966F8
extern Value_140765DC0 g_0000000141F6FE48;   // 0x0000000141F6FE48

struct Handle_140765DC0
{
    int nIndex;                             // bits 0-31
    unsigned short nGeneration;             // bits 32-47
    unsigned short nTable;                  // bits 48-63
};

// 0x0000000140765DC0
Value_140765DC0* sub_0000000140765DC0(Handle_140765DC0 tHandle)
{
    if (0x800 > tHandle.nTable)
    {
        Table_140765DC0* pTable = g_00000001419966F8[tHandle.nTable];
        if (pTable && (unsigned int)tHandle.nIndex != 0xFFFFFFFF)
        {
            int nIndex = tHandle.nIndex;
            if (nIndex >= 0 && nIndex < pTable->nCount
                && pTable->pEntries[nIndex].nIndex == nIndex
                && tHandle.nGeneration == pTable->pEntries[nIndex].nGeneration)
                return &pTable->pEntries[nIndex].tValue;
        }
    }
    return &g_0000000141F6FE48;
}
