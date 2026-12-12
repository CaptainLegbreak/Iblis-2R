struct Pool_1405EDB20
{
    char pad0[0x30];
    unsigned int* pSlots;   // 0x30
    char pad38[0x60 - 0x38];
    unsigned int nFree;     // 0x60
};

void sub_00000001405339A0(Pool_1405EDB20* pPool, unsigned int nHandle);   // 0x00000001405339A0

struct Release_1405EDB20
{
    void Run(const unsigned int* pHandle, Pool_1405EDB20** ppPool);
};

// 0x00000001405EDB20
void Release_1405EDB20::Run(const unsigned int* pHandle, Pool_1405EDB20** ppPool)
{
    Pool_1405EDB20* pPool = *ppPool;
    unsigned int nHandle = *pHandle;
    sub_00000001405339A0(pPool, nHandle);
    unsigned int nIndex = nHandle & 0xFFFFF;
    pPool->pSlots[nIndex] = ((nHandle & 0xFFF00000) + 0x100000) | pPool->nFree;
    pPool->nFree = nIndex;
}
