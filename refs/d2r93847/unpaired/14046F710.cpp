// 0x000000014046F710  Source/D2Game/Items/ItemMode.cpp
// Adapted from Iblis-Codex D2GAME_ITEMS_UpdateTransferredProperties (1.14d, Source/D2Game/ITEMS/ItemMode.cpp) and
// D2MOO (MIT): takes an item's properties off the unit that held it (its set bonus, its stat list, the off-hand
// weapon's list when it was dual wielded), and refreshes the unit's vitals. D2R keeps the item's pending event frame
// on the item and runs the event's D2RCore handler first.
#include "D2Assert.h"

struct D2GameStrc;
struct D2InventoryStrc;

struct D2UnitStrc
{
    unsigned int dwUnitType;                         // +0x00
    unsigned int dwClassId;                          // +0x04
    unsigned int dwUnitId;                           // +0x08
};

struct D2ItemDataStrc
{
    char _unk0x00[0x3C];
    int nEventFrame3C;                               // +0x3C
};

// blz::optional<int>: aligned raw storage and a flag.
struct alignas(8) D2OptionalIntStrc
{
    alignas(4) unsigned char aStorage[4];            // +0x00
    bool bHasValue;                                  // +0x04

    int& Value() { return *reinterpret_cast<int*>(aStorage); }
};

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
int sub_000000014034FB00_TestFlag(D2UnitStrc* pUnit, int nFlag);   // 0x000000014034FB00
int sub_000000014048B230_GetEventFrame(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, int nArg);   // 0x000000014048B230
D2ItemDataStrc* ITEMS_GetItemData(D2UnitStrc* pItem);   // 0x000000014034A500
void sub_000000014048B3C0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, const D2OptionalIntStrc* pKey, const D2OptionalIntStrc* pArg, D2OptionalIntStrc* pResult);   // 0x000000014048B3C0
void sub_0000000143E2B652_Unknown(D2UnitStrc* pUnit, int nValue);
void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nArg);   // 0x000000014048B890
D2UnitStrc* sub_00000001402F8120(D2UnitStrc* pItem, int nArg);   // 0x00000001402F8120
int ITEMS_GetItemQuality(D2UnitStrc* pItem);   // 0x000000014036CF60
void sub_00000001403D61C0(D2UnitStrc* pUnit, D2UnitStrc* pItem, int nArg1, int nArg2);   // 0x00000001403D61C0
D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
D2InventoryStrc* sub_00000001403AECF0(D2UnitStrc* pMonster);   // 0x00000001403AECF0
D2UnitStrc* INVENTORY_GetLeftHandWeapon(D2InventoryStrc* pInventory);   // 0x0000000140387690
int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, int nLine, const char* szFile);   // 0x000000014036E2D0
void STATLIST_ExpireUnitStatlist(D2UnitStrc* pUnit, D2UnitStrc* pItem);   // 0x00000001402F8290
int sub_0000000140348510(D2UnitStrc* pUnit);   // 0x0000000140348510
int ITEMS_CheckItemTypeId(D2UnitStrc* pUnit, int nTargetType);   // 0x0000000140373890
void sub_00000001402F81A0(D2UnitStrc* pUnit, D2UnitStrc* pItem, int bType);   // 0x00000001402F81A0
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
unsigned char ITEMS_GetInvPage(D2UnitStrc* pItem);   // 0x000000014036CFE0
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
void sub_0000000140475E00(unsigned char nDataSet, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nArg);   // 0x0000000140475E00
void sub_00000001402F3760(D2UnitStrc* pUnit);   // 0x00000001402F3760

// 0x000000014046F710
void D2GAME_ITEMS_UpdateTransferredProperties(D2GameStrc* pGame, D2UnitStrc* pItem, D2UnitStrc* pTarget, int bUpdateStatList, int bUpdateVitals)
{
#line 949 "D2Game\\src\\Items\\ItemMode.cpp"
    D2_ASSERT(pTarget);
    if (!pTarget)
    {
        return;
    }

#line 954 "D2Game\\src\\Items\\ItemMode.cpp"
    D2_ASSERT(pItem && UNITS_GetUnitType(pItem) == 4);
    if (!pItem || UNITS_GetUnitType(pItem) != 4)
    {
        return;
    }

    if (UNITS_GetUnitType(pTarget) == 0 && STATES_CheckState(pTarget, 7))
    {
        return;
    }

    const int nItemGUID = pItem->dwUnitId;
    if (sub_000000014034FB00_TestFlag(pTarget, 0x80000000))
    {
        const int nEventFrame = sub_000000014048B230_GetEventFrame(pGame, pTarget, 9, nItemGUID);
        ITEMS_GetItemData(pItem)->nEventFrame3C = nEventFrame;
        D2OptionalIntStrc tKey;
        tKey.bHasValue = true;
        tKey.Value() = nItemGUID;
        D2OptionalIntStrc tArg;
        tArg.bHasValue = false;
        D2OptionalIntStrc tResult;
        tResult.bHasValue = false;
        sub_000000014048B3C0(pGame, pTarget, 9, &tKey, &tArg, &tResult);
        if (tResult.bHasValue)
        {
            sub_0000000143E2B652_Unknown(pItem, tResult.Value());
        }
    }

    EVENT_DeleteEvent(pGame, pTarget, 9, nItemGUID);
    if (pTarget != sub_00000001402F8120(pItem, 0))
    {
        return;
    }

    if (ITEMS_GetItemQuality(pItem) == 5)
    {
        sub_00000001403D61C0(pTarget, pItem, 1, 0);
    }

    D2InventoryStrc* pInventory = nullptr;
    const int nUnitType = UNITS_GetUnitType(pTarget);
    D2UnitStrc* pLeftWeapon = nullptr;
    if (nUnitType == 0)
    {
        pInventory = UNITS_GetInventory(pTarget, "D2Game\\src\\Items\\ItemMode.cpp", 1010);
    }
    else if (nUnitType == 1)
    {
        pInventory = sub_00000001403AECF0(pTarget);
    }

    if (pInventory)
    {
        pLeftWeapon = INVENTORY_GetLeftHandWeapon(pInventory);
    }

    if (!ITEMS_CheckItemFlag(pItem, 0x100, 1022, "D2Game\\src\\Items\\ItemMode.cpp") || bUpdateStatList)
    {
        STATLIST_ExpireUnitStatlist(pTarget, pItem);
    }

    if (sub_0000000140348510(pTarget) && pLeftWeapon && ITEMS_CheckItemTypeId(pItem, 0x2D) && pLeftWeapon != pItem)
    {
        if (!ITEMS_CheckItemFlag(pLeftWeapon, 0x100, 1035, "D2Game\\src\\Items\\ItemMode.cpp") || bUpdateStatList)
        {
            if (sub_00000001402F8120(pLeftWeapon, 0))
            {
                sub_00000001402F81A0(pTarget, pLeftWeapon, 1);
            }
        }
    }

    if (UNITS_GetUnitMode(pItem) == 2 || (UNITS_GetUnitMode(pItem) == 0 && !ITEMS_GetInvPage(pItem)))
    {
        if (UNITS_GetUnitType(pTarget) == 0)
        {
            sub_0000000140475E00(UNITS_GetDataSet(pTarget), pTarget, pItem, 0);
        }
    }

    if (bUpdateVitals)
    {
        sub_00000001402F3760(pTarget);
    }
}
