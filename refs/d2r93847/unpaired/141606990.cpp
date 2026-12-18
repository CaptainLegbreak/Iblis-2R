// The value for the key: 0x141607800 finds the slot, the value table is at +0x28; -1 when empty or not found.
// Written from the disassembly.

struct sub_0000000141606990_Map
{
    char _unk0x00[0x8];
    int nCount;                                      // +0x08
    char _unk0x0C[0x1C];
    int* pValues;                                    // +0x28
};

int sub_0000000141607800(sub_0000000141606990_Map* pMap, void* pKey);   // 0x0000000141607800

// 0x0000000141606990
int sub_0000000141606990(sub_0000000141606990_Map* pMap, void* pKey)
{
    if (pMap->nCount > 0)
    {
        const int nIndex = sub_0000000141607800(pMap, pKey);
        if (nIndex >= 0)
            return pMap->pValues[nIndex];
    }

    return -1;
}
