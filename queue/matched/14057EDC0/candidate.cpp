struct Pool_14057EDC0
{
    char pad0[0x30];
    unsigned int* pSlots;   // 0x30
    char pad38[0x60 - 0x38];
    unsigned int nFree;     // 0x60
};

void sub_00000001404C5100(void* pPool, int nHandle);   // 0x00000001404C5100

struct Release_14057EDC0
{
    void Run(const unsigned int* pHandle, Pool_14057EDC0** ppPool);
};

// 0x000000014057EDC0
void Release_14057EDC0::Run(const unsigned int* pHandle, Pool_14057EDC0** ppPool)
{
    Pool_14057EDC0* pPool = *ppPool;
    unsigned int nHandle = *pHandle;
    sub_00000001404C5100(pPool, nHandle);
    unsigned int nIndex = nHandle & 0xFFFFF;
    pPool->pSlots[nIndex] = ((nHandle & 0xFFF00000) + 0x100000) | pPool->nFree;
    pPool->nFree = nIndex;
}
