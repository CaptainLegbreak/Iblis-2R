struct Entry_140781930
{
    char aUnknown00[0x34];
    int nLocked;                            // 0x34
    char aUnknown38[0x40 - 0x38];
};

struct sub_000000014078FDB0_Pool
{
    Entry_140781930* pEntries;              // 0x00
    int nCount;                             // 0x08
    char aUnknown0C[0x18 - 0x0C];
    int nUsed;                              // 0x18
    char aUnknown1C[0x28 - 0x1C];
};

struct Table_140781930
{
    int* pIds;                              // 0x00
    int nCapacity;                          // 0x08
    int nIdCount;                           // 0x0C
    char aUnknown10[0x30 - 0x10];
    sub_000000014078FDB0_Pool aPools[4];               // 0x30
    int nActive;                            // 0xD0
};

void sub_00000001407905C0(sub_000000014078FDB0_Pool* pPool, int nIndex);   // 0x00000001407905C0
void sub_000000014078FDB0(sub_000000014078FDB0_Pool* pPool, int nIndex);   // 0x000000014078FDB0

// Frees a handle: clears every reference to it in the id list, drops the active count, then, when the handle's slot
// in its pool (low two bits pick the pool, the rest is the index) exists and is not locked, releases it there.
// 0x0000000140781930
void sub_0000000140781930(Table_140781930* pTable, int nHandle)
{
    for (int i = 0; i < pTable->nIdCount; ++i)
    {
        if (pTable->pIds[i] == nHandle)
            pTable->pIds[i] = -1;
    }
    --pTable->nActive;
    sub_000000014078FDB0_Pool* pPool = &pTable->aPools[nHandle & 3];
    int nIndex = nHandle >> 2;
    if (nIndex >= 0 && pPool->nCount > nIndex && pPool->pEntries[nIndex].nLocked == 0)
    {
        sub_00000001407905C0(pPool, nIndex);
        sub_000000014078FDB0(pPool, nIndex);
        --pPool->nUsed;
    }
}
