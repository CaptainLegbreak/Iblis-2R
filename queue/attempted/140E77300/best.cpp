extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Item_140E77300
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
        return g_0000000141C48F60;
    }
};

struct List_140E77300
{
    char aUnk00[0x10];
    Item_140E77300** ppItems;   // 0x10
    unsigned int nItems;        // 0x18
};

// Returns the first item whose key list holds the given key, or null.
// 0x0000000140E77300
Item_140E77300* sub_0000000140E77300(List_140E77300* pList, void* pKey)
{
    for (unsigned int i = 0; i < pList->nItems; ++i)
    {
        Item_140E77300* pItem = pList->ppItems[i];
        if (pItem->IndexOf(pKey) != g_0000000141C48F60)
            return pItem;
    }
    return nullptr;
}
