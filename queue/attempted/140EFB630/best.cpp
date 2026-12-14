extern int g_0000000141D38140;   // 0x0000000141D38140

struct Item_140EFB630
{
    char aUnk00[0x28];
    void** ppKeys;          // 0x28
    unsigned int nKeys;     // 0x30

    int IndexOf(void* pKey) const
    {
        for (unsigned int i = 0; i < nKeys; ++i)
        {
            if (ppKeys[i] == pKey)
                return (int)i;
        }
        return g_0000000141D38140;
    }
};

struct List_140EFB630
{
    char aUnk00[0x10];
    Item_140EFB630** ppItems;   // 0x10
    unsigned int nItems;        // 0x18
};

// Returns the first item whose key list holds the given key, or null.
// 0x0000000140EFB630
Item_140EFB630* sub_0000000140EFB630(List_140EFB630* pList, void* pKey)
{
    for (unsigned int i = 0; i < pList->nItems; ++i)
    {
        Item_140EFB630* pItem = pList->ppItems[i];
        if (pItem->IndexOf(pKey) != g_0000000141D38140)
            return pItem;
    }
    return nullptr;
}
