struct Entry_1409D6340
{
    void* pKey;                             // 0x00
    char tValue[8];                         // 0x08
};

struct Table_1409D6340
{
    unsigned int n00;                       // 0x00
    unsigned int nSlots;                    // 0x04
    void* p08;                              // 0x08
    unsigned int (*pfnHash)(void** ppKey);  // 0x10
    bool (*pfnEqual)(Entry_1409D6340* pEntry, void** ppKey);   // 0x18
    Entry_1409D6340** ppSlots;              // 0x20
};

// Looks the key up in the open-addressed table (probing downwards and wrapping) and returns the entry's value, or null.
// 0x00000001409D6340
void* sub_00000001409D6340(void* pKeyIn, Table_1409D6340* pTable)
{
    void* pKey = pKeyIn;
    Entry_1409D6340** ppSlots = pTable->ppSlots;
    Entry_1409D6340** ppSlot = &ppSlots[pTable->pfnHash(&pKey) % pTable->nSlots];
    while (*ppSlot)
    {
        if (pTable->pfnEqual(*ppSlot, &pKey))
            break;
        if (--ppSlot < ppSlots)
            ppSlot = &ppSlots[pTable->nSlots - 1];
    }
    Entry_1409D6340* pEntry = *ppSlot;
    return pEntry ? pEntry->tValue : nullptr;
}
