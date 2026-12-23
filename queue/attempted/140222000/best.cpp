// iblis: std:c++17
// Drops the item on the cursor into the panel's grid at a position: checks the place, that the item may go there and
// that the player may act, then hands the item over at that position. False when anything refuses.
#include <optional>

struct ItemData
{
    char unk0x00[0x55];
    unsigned char page;                     // 0x55
};
struct Unit
{
    int type;                               // 0x00
    int nClassId;                           // 0x04
    int nId;                                // 0x08
    int nMode;                              // 0x0C
    ItemData* pItemData;                    // 0x10
    char pad18[0x1BD - 0x18];
    unsigned char nDataSet;                 // 0x1BD
};
struct Inventory
{
    int signature;                          // 0x00
    char pad04[0x40 - 0x04];
    Unit* pCursorItem;                      // 0x40
};
struct Position_1401F4BA0
{
    int nX;
    int nY;
};
struct Record_14025BCE0
{
    char pad00[0x80];
    int dwCode;                             // 0x80
};
struct Settings_077F30
{
    char pad00[0x5C];
    unsigned char n5C;                      // 0x5C
};

extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
struct Unit_14027D6D0;
void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);   // 0x000000014027D6D0
int sub_000000014027F560(Unit* pUnit, unsigned char nForm, int bFlag);   // 0x000000014027F560
// iblis: differs the same unit, seen through the type this unit names
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
int sub_0000000140286670(Inventory* pInventory, Unit* pItem, int nX, int nY, unsigned int nRecord, Unit** ppHit, int* pHitCount, unsigned char nPage);   // 0x0000000140286670
int sub_00000001400C5B40(Unit* p);   // 0x00000001400C5B40
bool sub_0000000140190090();   // 0x0000000140190090
bool sub_000000014016B660(Unit* pItem, Unit* pTarget, unsigned char nAction, unsigned char nPage, bool bFlag, const std::optional<Position_1401F4BA0>& tPosition);   // 0x000000014016B660
// iblis: differs returns whether the item was handed over (al is read)

struct Panel_140222000
{
    char pad000[0x5C4];
    int nUnitId;                            // 0x5C4
    int nUnitType;                          // 0x5C8
    char pad5CC[0x630 - 0x5CC];
    unsigned char nPage;                    // 0x630

    bool Drop(const Position_1401F4BA0& tPosition);
};

inline Unit* GetUnit(int nUnitId, int nUnitType)
{
    if (nUnitId == -1 && nUnitType == 6)
        return nullptr;
    return sub_000000014006DD30(nUnitId, nUnitType);
}

inline Unit* INVENTORY_GetCursorItem(Inventory* pInventory)
{
    if (!pInventory)
        return nullptr;
    if (pInventory->signature == 0x1020304)
        return pInventory->pCursorItem;
    return nullptr;
}

// 0x0000000140222000
bool Panel_140222000::Drop(const Position_1401F4BA0& tPosition)
{
    Unit* pUnit = nullptr;
    if (nUnitId != -1 || nUnitType != 6)
        pUnit = sub_000000014006DD30(nUnitId, nUnitType);
    Inventory* pInventory = (Inventory*)sub_000000014027D6D0((Unit_14027D6D0*)pUnit);
    Unit* pItem = INVENTORY_GetCursorItem((Inventory*)sub_000000014027D6D0((Unit_14027D6D0*)sub_0000000140073B10(g_PlayerIndex)));
    const int nRecord = sub_000000014027F560(pUnit, nPage, g_0000000141E11688 ? g_0000000141E11688->n5C != 1 : 1);
    Record_14025BCE0* pItemsTxt = sub_000000014025BCE0(pItem ? pItem->nDataSet : 0, pItem ? pItem->nClassId : -1);
    if (nPage == 3 && pItemsTxt && pItemsTxt->dwCode == ' xob')
        return false;

    Unit* pHit = nullptr;
    int nHitCount = 0;
    if (!sub_0000000140286670(pInventory, pItem, tPosition.nX, tPosition.nY, nRecord, &pHit, &nHitCount, nPage))
        return false;
    if (sub_00000001400C5B40(pItem))
        return false;
    if (!sub_0000000140190090())
        return false;

    const std::optional<Position_1401F4BA0> tDrop = tPosition;
    const unsigned char nItemPage = (pItem && pItem->type == 4 && pItem->pItemData) ? pItem->pItemData->page : 0xFF;
    return sub_000000014016B660(pItem, pUnit, nPage, nItemPage, false, tDrop);
}
