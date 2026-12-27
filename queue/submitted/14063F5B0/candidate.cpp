// Returns the widget of the list item that has the keyboard's focus, or nullptr when no item has it or when that item
// is scrolled out of view. The list keeps widgets only for the items in view, in order.
struct ListItem_14063F5B0
{
    char _unk0x00[0x55C];
    int nIndex;                             // 0x55C
};

struct Optional_14063F5B0
{
    int nValue;                             // 0x00
    bool bSet;                              // 0x04
};

struct ItemList_14063F5B0
{
    ListItem_14063F5B0** ppItems;           // 0x00
    unsigned long long nCount;              // 0x08
};

struct RecyclingList_14063F5B0
{
    char _unk0x00[0x118];
    Optional_14063F5B0 tFocused;            // 0x118
    char _unk0x120[0xAC];
    int nVisible;                           // 0x1CC
    ItemList_14063F5B0 tItems;              // 0x1D0
};

inline int GetIndex(const ListItem_14063F5B0* pItem)
{
    return pItem->nIndex;
}

inline bool IsVisible(const RecyclingList_14063F5B0* pList, int nIndex)
{
    if (!pList->nVisible)
        return false;
    const unsigned long long nLast = (unsigned long long)pList->nVisible < pList->tItems.nCount ? (unsigned long long)pList->nVisible : pList->tItems.nCount;
    return nIndex >= GetIndex(pList->tItems.ppItems[0]) && nIndex <= GetIndex(pList->tItems.ppItems[(int)nLast - 1]);
}

inline ListItem_14063F5B0* GetItem(const RecyclingList_14063F5B0* pList, int nIndex)
{
    ListItem_14063F5B0* pItem = nullptr;
    if (IsVisible(pList, nIndex))
    {
        const int nListIndex = nIndex - GetIndex(pList->tItems.ppItems[0]);
        if (nListIndex >= 0 && (unsigned long long)nListIndex < pList->tItems.nCount)
            pItem = pList->tItems.ppItems[nListIndex];
    }
    return pItem;
}

// 0x000000014063F5B0
ListItem_14063F5B0* sub_000000014063F5B0(const RecyclingList_14063F5B0* pList)
{
    return pList->tFocused.bSet ? GetItem(pList, pList->tFocused.nValue) : nullptr;
}
