struct ItemData_14035E190
{
    int nQuality;                           // 0x00
    char pad04[0x14];
    unsigned int dwFlags;                   // 0x18
    char pad1C[0x39];
    unsigned char n55;                      // 0x55
    char pad56[0x06];
    unsigned char n5C;                      // 0x5C
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int dwMode;                             // 0x0C
    ItemData_14035E190* pItemData;          // 0x10
};
struct Target_14035EB80;
void sub_000000014035D020(Target_14035EB80* pTarget, D2UnitStrc* pItem, unsigned char nAction, int nUnused, int nFlag);   // 0x000000014035D020

inline bool IsItem(const D2UnitStrc* pUnit) { return pUnit && pUnit->dwUnitType == 4; }
inline bool HasData(const D2UnitStrc* pItem) { return IsItem(pItem) && pItem->pItemData; }
inline unsigned char Get55(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4)
    {
        if (!pItem->pItemData)
            return 0xFF;
        return pItem->pItemData->n55;
        
    }
    return 0xFF;
}
inline unsigned char Get5C(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4)
    {
        if (!pItem->pItemData)
            return 0xFF;
        return pItem->pItemData->n5C;
        
    }
    return 0xFF;
}
inline void Set55(D2UnitStrc* pItem, unsigned char n)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        pItem->pItemData->n55 = n;
    return;
}

enum Quality_14035E190 { QUALITY_NONE, QUALITY_LAST = 9 };
inline int GetQuality(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->nQuality;
    return 0;
}
inline int CheckFlag(D2UnitStrc* pItem, unsigned int dwMask)
{
    if (pItem && pItem->dwUnitType == 4)
    {
        if (!pItem->pItemData)
            return 0;
        return pItem->pItemData->dwFlags & dwMask;
    }
    return 0;
}

// Tells the client what one of two item commands did: 0x38 names the item, 0x39 moves it.
// 0x000000014035E190
void sub_000000014035E190(Target_14035EB80* pTarget, void* pUnused, D2UnitStrc* pItem, unsigned char nCommand)
{
    int nUnused;
    switch (nCommand)
    {
    case 0x38:
    {
        int nFlag = 0;
        const auto nQuality = GetQuality(pItem);
        switch (nQuality)
        {
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            if (!CheckFlag(pItem, 0x10))
                nFlag = 1;
            break;
        }
        sub_000000014035D020(pTarget, pItem, 11, nUnused, nFlag);
        break;
    }
    case 0x39:
    {
        const unsigned char nOld = Get55(pItem);
        Set55(pItem, Get5C(pItem));
        sub_000000014035D020(pTarget, pItem, 12, nUnused, 0);
        Set55(pItem, nOld);
        break;
    }
    }
}
