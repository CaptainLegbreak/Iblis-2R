// iblis: std:c++17
#include <optional>

struct ItemData_140223C80
{
    char pad00[0x55];
    unsigned char page;                     // 0x55
};
struct Unit_140223C80
{
    int type;                               // 0x00
    int nClassId;                           // 0x04
    int nId;                                // 0x08
    int nMode;                              // 0x0C
    ItemData_140223C80* pItemData;          // 0x10
};
struct Inventory_140223C80
{
    unsigned int nSignature;                // 0x00
    char pad04[0x40 - 0x04];
    Unit_140223C80* pCursorItem;            // 0x40
};
struct Position_140223C80
{
    int nX;
    int nY;
};
struct Panel_140223C80
{
    char pad000[0x5C4];
    int nUnitId;                            // 0x5C4
    int nUnitType;                          // 0x5C8
    char pad5CC[0x630 - 0x5CC];
    unsigned char nPage;                    // 0x630
};
struct Unit_14027D6D0;

extern int g_PlayerIndex;   // 0x0000000141EBE5EC
Unit_140223C80* sub_0000000140073B10(int nId);   // 0x0000000140073B10
Unit_140223C80* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);   // 0x000000014027D6D0
bool sub_0000000140222000(Panel_140223C80* pThis, const std::optional<Position_140223C80>& tPosition);   // 0x0000000140222000
bool sub_000000014016B660(Unit_140223C80* pItem, Unit_140223C80* pTarget, unsigned char nPage, unsigned char nItemPage, bool bFlag, const std::optional<Position_140223C80>& tPosition);   // 0x000000014016B660

inline Unit_140223C80* INVENTORY_GetCursorItem_140223C80(Inventory_140223C80* pInventory)
{
    if (!pInventory)
        return nullptr;
    if (pInventory->nSignature == 0x1020304)
        return pInventory->pCursorItem;
    return nullptr;
}

// 0x0000000140223C80
bool sub_0000000140223C80(Panel_140223C80* pThis, const std::optional<Position_140223C80>& tPosition)
{
    if (!sub_0000000140222000(pThis, tPosition))
    {
        Unit_140223C80* pPlayer = sub_0000000140073B10(g_PlayerIndex);
        Unit_140223C80* pItem = nullptr;
        if (pPlayer)
        {
            Inventory_140223C80* pInventory = (Inventory_140223C80*)sub_000000014027D6D0((Unit_14027D6D0*)pPlayer);
            pItem = INVENTORY_GetCursorItem_140223C80(pInventory);
        }
        std::optional<Position_140223C80> tEmpty;
        unsigned char nItemPage = (pItem && pItem->type == 4 && pItem->pItemData) ? pItem->pItemData->page : 0xFF;
        Unit_140223C80* pTarget = nullptr;
        if (pThis->nUnitId != -1 || pThis->nUnitType != 6)
            pTarget = sub_000000014006DD30(pThis->nUnitId, pThis->nUnitType);
        return sub_000000014016B660(pItem, pTarget, pThis->nPage, nItemPage, false, tEmpty);
    }
    return true;
}
