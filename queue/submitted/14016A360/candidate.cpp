

// Non-original: an argument passed as a class of one member; only the order of the register loads depends on it.
template<class T> struct Par_E { T n; __forceinline Par_E(T x) : n(x) {} };
// Non-original, no code: the value read once, before what follows; it settles the order of the loads.
struct ItemData_14016A360
{
    char _unk0x00[0x4E];
    unsigned short nValue;                           // +0x4E
};

struct Unit_14016A360
{
    int dwUnitType;                                  // +0x00
    unsigned int dwClassId;                          // +0x04
    int id;                                          // +0x08
    int mode;                                        // +0x0C
    ItemData_14016A360* pItemData;                   // +0x10
};

int IsA(void* pObject, int nType);   // 0x0000000140273980

// Reads the item's 16-bit value at 0x4E; 0 for anything that is not an item with data.
inline unsigned short GetItemValue_14016A360(Unit_14016A360* pItem)
{
    if (pItem && pItem->dwUnitType == 4)
    {
        if (!pItem->pItemData)
            return 0;
        return (pItem->pItemData->nValue);
    }
    return 0;
}

// True when the first item is of type 0x16, the second of type 0x12, and both carry the same value.
// 0x000000014016A360
bool sub_000000014016A360(Par_E<Unit_14016A360*> pFirst_c, Unit_14016A360* pSecond)
{
    if (!IsA(pFirst_c.n, 0x16) || !IsA(pSecond, 0x12))
        return false;
    if (GetItemValue_14016A360(pFirst_c.n) != GetItemValue_14016A360(pSecond))
        return false;
    return true;
}
