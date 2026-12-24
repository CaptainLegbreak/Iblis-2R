void* sub_00000001414F7728(unsigned long long nSize);   // 0x00000001414F7728
// iblis: differs the verified declaration is a placeholder void(); this jump thunk to the allocator takes a size and returns the block

struct Table_141443230
{
    int nCount;         // 0x00
    int nCapacity;      // 0x04
    int n08;            // 0x08
    char pad0C[0x4];
    int* pEntries;      // 0x10
};

// Allocates a zeroed table of 32 entries.
// 0x0000000141443230
int sub_0000000141443230(Table_141443230* pTable)
{
    pTable->pEntries = (int*)sub_00000001414F7728(0x80);
    if (!pTable->pEntries)
        return -2;
    for (int i = 0; i < 32; i++)
        pTable->pEntries[i] = 0;
    pTable->nCount = 0;
    pTable->nCapacity = 32;
    pTable->n08 = 0;
    return 0;
}
