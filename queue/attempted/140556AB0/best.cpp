struct Item_140556AB0
{
    char pad00[0x10];
};

struct Store_140556AB0
{
    void* pUnknown00;                       // 0x00
    volatile unsigned int** ppFirst;                 // 0x08
    volatile unsigned int** ppLast;                  // 0x10
    char pad18[0x20];
    Item_140556AB0* pItems;                 // 0x38
};

Store_140556AB0* sub_000000014058D980(void* pContext);   // 0x000000014058D980

// 0x0000000140556AB0
Item_140556AB0* sub_0000000140556AB0(void* pContext, unsigned int nHandle)
{
    Store_140556AB0* pStore = sub_000000014058D980(pContext);
    unsigned long long nPage = (nHandle >> 8) & 0xFFF;
    if (nPage < (unsigned long long)(pStore->ppLast - pStore->ppFirst))
    {
        volatile unsigned int* pEntries = pStore->ppFirst[nPage];
        if (pEntries && (pEntries[nHandle & 0xFF] & 0xFFFFF) != 0xFFFFF)
            return &pStore->pItems[pEntries[nHandle & 0xFF]];
    }
    return nullptr;
}
