// Adapted from Iblis-Codex sRestoreWeapon (1.14d, Source/D2Game/PLAYER/PlrModes.cpp) and D2MOO (MIT). D2R checks the
// quantity first, then moves a matching reload stack from the backpack into the weapon's place through the item
// location helpers and the inventory change notifications.
#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;
struct D2InventoryStrc;

struct D2PathPointStrc
{
    unsigned short X;
    unsigned short Y;
};

struct ItemLocation
{
    int nMode;
    int nPage;
    unsigned short nX;
    unsigned short nY;
    int nCell;

    ItemLocation() {}
};

int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5C60
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x00000001402F7D10
D2PathPointStrc sub_000000014034A110(D2UnitStrc* pItem);   // 0x000000014034A110
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
unsigned char sub_000000014036CA10(D2UnitStrc* pItem);   // 0x000000014036CA10
unsigned char ITEMS_GetInvPage(D2UnitStrc* pItem);   // 0x000000014036CFE0
void ITEMS_SetItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, int bSet);   // 0x000000014036D8F0
int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, int nLine, const char* szFile);   // 0x000000014036E2D0
int ITEMS_GetPrimaryType(D2UnitStrc* pUnit);   // 0x0000000140372C90
int ITEMS_CheckItemTypeId(D2UnitStrc* pUnit, int nTargetType);   // 0x0000000140373890
int ITEMS_IsMagSetRarUniCrfOrTmp(D2UnitStrc* pItem);   // 0x00000001403741C0
unsigned int ITEMS_GetReload(D2UnitStrc* pItem);   // 0x0000000140374580
unsigned int ITEMS_CheckIfStackable(D2UnitStrc* pUnit);   // 0x0000000140374660
int ITEMS_IsThrowable(D2UnitStrc* pUnit);   // 0x0000000140374710
int sub_0000000140375900(D2UnitStrc* pItem, const char* szFile, int nLine);   // 0x0000000140375900
ItemLocation ITEMS_GetItemLocation(D2UnitStrc* pItem);   // 0x0000000140382D20
// iblis: differs returned by value: the hidden result pointer the definition spells out
// iblis: differs returned by value (the hidden result pointer the definition spells out)   // 0x0000000140382D20
D2UnitStrc* sub_0000000140386BE0(D2InventoryStrc* pInventory, int nItemType, D2UnitStrc* pPrevious);   // 0x0000000140386BE0
void sub_000000014043EC10(D2GameStrc* pGame, D2UnitStrc* pItem);   // 0x000000014043EC10
void sub_000000014046E680(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pItem);   // 0x000000014046E680
bool sub_0000000140471E90(D2UnitStrc* pPlayer, ItemLocation* pOldLocations, ItemLocation* pNewLocations, int* pIds, unsigned long long nCount, bool bFlag);   // 0x0000000140471E90
bool sub_0000000140472590(D2UnitStrc* pPlayer, ItemLocation* pAdds, ItemLocation* pRemoves, int* pAddIds, int* pRemoveIds, unsigned long long nAdds, unsigned long long nRemoves, bool bFlag);   // 0x0000000140472590
void sub_0000000140535F60(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pItem, int nCmd, int nFlags, int nMode, int nPage, int nCell, D2PathPointStrc tPosition);   // 0x0000000140535F60

// 0x000000014042EAA0
void sRestoreWeapon(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pWeapon)
{
    if (STATLIST_UnitGetStatValue(pWeapon, 70, 0) > 0)
    {
        return;
    }

    if (STATLIST_UnitGetItemStatOrSkillStatValue(pWeapon, 125, 0))
    {
        STATLIST_SetUnitStat(pWeapon, 70, 0, 0);
        return;
    }

    if (!ITEMS_CheckIfStackable(pWeapon) && !ITEMS_IsThrowable(pWeapon))
    {
        return;
    }

    if (ITEMS_CheckItemTypeId(pWeapon, 0x2D) && ITEMS_IsMagSetRarUniCrfOrTmp(pWeapon))
    {
        if (!ITEMS_CheckItemFlag(pWeapon, 0x100, 1475, "D2Game\\src\\Player\\PlrModes.cpp"))
        {
            sub_000000014046E680(pGame, pPlayer, pWeapon);
        }
        return;
    }

    D2UnitStrc* pItem = nullptr;
    if (ITEMS_GetReload(pWeapon))
    {
        do
        {
            const int nItemType = ITEMS_GetPrimaryType(pWeapon);
            D2InventoryStrc* pInventory = UNITS_GetInventory(pPlayer, "D2Game\\src\\Player\\PlrModes.cpp", 1482);
            pItem = sub_0000000140386BE0(pInventory, nItemType, pItem);
        } while (pItem && (UNITS_GetUnitClassId(pWeapon, "D2Game\\src\\Player\\PlrModes.cpp", 1482) != UNITS_GetUnitClassId(pItem, "D2Game\\src\\Player\\PlrModes.cpp", 1482)
                           || ITEMS_CheckItemFlag(pItem, 0x100, 1482, "D2Game\\src\\Player\\PlrModes.cpp")));
    }

    ITEMS_SetItemFlag(pWeapon, 0x4000, 0);
    int nCmd = 0x20;
    if (sub_0000000140375900(pWeapon, "D2Game\\src\\Player\\PlrModes.cpp", 1486))
    {
        nCmd = 0x21;
    }

    ItemLocation tWeaponLocation = ITEMS_GetItemLocation(pWeapon);
    int nWeaponId = UNITS_GetUnitId(pWeapon, "D2Game\\src\\Player\\PlrModes.cpp", 1490);
    sub_0000000140535F60(pGame, pPlayer, pWeapon, nCmd, 0x10, tWeaponLocation.nMode, tWeaponLocation.nPage, tWeaponLocation.nCell, *reinterpret_cast<D2PathPointStrc*>(&tWeaponLocation.nX));

#line 1493 "D2Game\\src\\Player\\PlrModes.cpp"
    D2_ASSERT(sub_0000000140472590(pPlayer, nullptr, &tWeaponLocation, nullptr, &nWeaponId, 0, 1, false));

    sub_000000014043EC10(pGame, pWeapon);

    if (pItem)
    {
        int nItemId = UNITS_GetUnitId(pItem, "D2Game\\src\\Player\\PlrModes.cpp", 1500);
        ItemLocation tItemLocation = ITEMS_GetItemLocation(pItem);
        if (sub_0000000140471E90(pPlayer, &tItemLocation, &tWeaponLocation, &nItemId, 1, false))
        {
            ITEMS_SetItemFlag(pItem, 0x4000, 0);
            sub_0000000140535F60(pGame, pPlayer, pItem, sub_0000000140375900(pItem, "D2Game\\src\\Player\\PlrModes.cpp", 1505) != 0, 0x8000,
                                 UNITS_GetUnitMode(pItem), ITEMS_GetInvPage(pItem), sub_000000014036CA10(pItem), sub_000000014034A110(pItem));
        }
    }
}
