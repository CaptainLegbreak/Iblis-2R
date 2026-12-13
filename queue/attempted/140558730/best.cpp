struct Item_140558730
{
    char pad00[0x68];
};

struct Store_140558730
{
    void* pUnknown00;                       // 0x00
    volatile unsigned int** ppFirst;                 // 0x08
    volatile unsigned int** ppLast;                  // 0x10
    char pad18[0x20];
    Item_140558730* pItems;                 // 0x38
};

Store_140558730* sub_000000014058E7F0(void* pContext);   // 0x000000014058E7F0

// 0x0000000140558730
Item_140558730* sub_0000000140558730(void* pContext, unsigned int nHandle)
{
    Store_140558730* pStore = sub_000000014058E7F0(pContext);
    unsigned long long nPage = (nHandle >> 8) & 0xFFF;
    if (nPage < (unsigned long long)(pStore->ppLast - pStore->ppFirst))
    {
        volatile unsigned int* pEntries = pStore->ppFirst[nPage];
        if (pEntries && (pEntries[nHandle & 0xFF] & 0xFFFFF) != 0xFFFFF)
            return &pStore->pItems[pEntries[nHandle & 0xFF]];
    }
    return nullptr;
}
