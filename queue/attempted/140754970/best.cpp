struct Counter_140754970
{
    char pad0[0x8];
    struct Inner_140754970* pInner; // 0x08
    bool bBonus;            // 0x10
    char pad11[0x14 - 0x11];
    int nTotal;             // 0x14
};

struct Inner_140754970
{
    char pad0[0x8];
    void* pItems;           // 0x08
};

int sub_0000000140A6CFB0(Inner_140754970** ppInner);   // 0x0000000140A6CFB0

// 0x0000000140754970
int sub_0000000140754970(Counter_140754970* pCounter)
{
    int nBase = pCounter->bBonus ? 5 : 0;
    int nTotal = nBase;
    if (pCounter->pInner && pCounter->pInner->pItems)
        nTotal = sub_0000000140A6CFB0(&pCounter->pInner) + nBase;
    pCounter->nTotal = nTotal;
    return nTotal;
}
