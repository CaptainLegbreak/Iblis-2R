struct Entry_1407141E0
{
    char aUnknown00[0x34];
    int nLocked;                            // 0x34
    char aUnknown38[0x40 - 0x38];
};

struct sub_000000014071E7E0_Pool
{
    Entry_1407141E0* pEntries;              // 0x00
    int nCount;                             // 0x08
    char aUnknown0C[0x18 - 0x0C];
    int nUsed;                              // 0x18
    char aUnknown1C[0x28 - 0x1C];
};

struct Table_1407141E0
{
    int* pIds;                              // 0x00
    int nCapacity;                          // 0x08
    int nIdCount;                           // 0x0C
    char aUnknown10[0x30 - 0x10];
    sub_000000014071E7E0_Pool aPools[4];               // 0x30
    int nActive;                            // 0xD0
};

void sub_000000014071EFF0(sub_000000014071E7E0_Pool* pPool, int nIndex);   // 0x000000014071EFF0
void sub_000000014071E7E0(sub_000000014071E7E0_Pool* pPool, int nIndex);   // 0x000000014071E7E0

// Frees a handle: clears every reference to it in the id list, drops the active count, then, when the handle's slot
// in its pool (low two bits pick the pool, the rest is the index) exists and is not locked, releases it there.
// 0x00000001407141E0
void sub_00000001407141E0(Table_1407141E0* pTable, int nHandle)
{
    for (int i = 0; i < pTable->nIdCount; ++i)
    {
        if (pTable->pIds[i] == nHandle)
            pTable->pIds[i] = -1;
    }
    --pTable->nActive;
    sub_000000014071E7E0_Pool* pPool = &pTable->aPools[nHandle & 3];
    int nIndex = nHandle >> 2;
    if (nIndex >= 0 && pPool->nCount > nIndex && pPool->pEntries[nIndex].nLocked == 0)
    {
        sub_000000014071EFF0(pPool, nIndex);
        sub_000000014071E7E0(pPool, nIndex);
        --pPool->nUsed;
    }
}
