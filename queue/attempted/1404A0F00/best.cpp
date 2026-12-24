// Looks a key up across the nine item groups: an item of that type, or a reference item (type 0x32) whose table
// entry carries the key, gives its value; the placeholder value 0xE8D is resolved through the table.
struct Item_1404A0F00
{
    int nRef;                               // 0x00
    int nType;                              // 0x04
    unsigned short nValue;                  // 0x08
};

struct Group_1404A0F00
{
    Item_1404A0F00* pItems;                 // 0x00
    unsigned long long nCount;              // 0x08
    void* p10;                              // 0x10
};

struct Entry_1404A0F00
{
    void* p00;                              // 0x00
    unsigned short* pValue;                 // 0x08
    int nKey;                               // 0x10
    int nIndex;                             // 0x14
};

extern Group_1404A0F00 g_0000000141D269A0[9];   // 0x0000000141D269A0
extern const Entry_1404A0F00 g_000000014156BFC0[];   // 0x000000014156BFC0

inline const Entry_1404A0F00* GetEntry_1404A0F00(int nIndex)
{
    if (nIndex < 0x29 && g_000000014156BFC0[nIndex].nIndex == nIndex)
        return &g_000000014156BFC0[nIndex];
    return nullptr;
}

inline unsigned short Resolve_1404A0F00(const Item_1404A0F00* pItem)
{
    if (pItem->nValue == 0xE8D)
    {
        if (pItem->nRef == 0x2A)
            return 0xE8D;
        return *GetEntry_1404A0F00(pItem->nRef)->pValue;
    }
    return pItem->nValue;
}

// 0x00000001404A0F00
unsigned short sub_00000001404A0F00(int nKey)
{
    for (int g = 0; g < 9; ++g)
    {
        Group_1404A0F00* pGroup = &g_0000000141D269A0[g];
        for (int i = 0; i < pGroup->nCount; ++i)
        {
            const Item_1404A0F00* pItem = &pGroup->pItems[i];
            if (pItem->nType == 0x32)
            {
                const Entry_1404A0F00* pEntry = GetEntry_1404A0F00(pItem->nRef);
                if (pEntry && pEntry->nKey == nKey)
                    return Resolve_1404A0F00(pItem);
            }
            else if (pItem->nType == nKey)
            {
                return Resolve_1404A0F00(pItem);
            }
        }
    }
    return 0xFFFF;
}
