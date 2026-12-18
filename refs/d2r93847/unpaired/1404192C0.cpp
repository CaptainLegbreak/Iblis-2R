// 0x00000001404192C0  Source/D2Game/Player/PlrMsgCheats.cpp
// D2R-only (cheats): finds who holds pItem, for the item cheats. Resets the owner record (id -1, type 6, both flags
// clear), then walks every player of the game (the 128 player lists, next through 0x140490010): an item in a
// player's inventory or on its cursor sets the owner id and type (on the cursor also the cursor flag). With no owner
// found, tries each monster class of the cheat's list (CmnAccess.h line 963 range check against monstats) through
// 0x140502C90's inventory; a hit there sets the second flag and the owner to the list index.
#include "D2Assert.h"

struct D2InventoryStrc;
struct D2UnitStrc;

struct D2GameStrc
{
    unsigned char _unk0x0000[0x106];
    unsigned char nDataSet;                          // +0x106
    unsigned char _unk0x0107[0x2129];
    D2UnitStrc* pPlayerList[128];                    // +0x2230
};

struct D2DataTables
{
    unsigned char _unk0x000[0xF60];
    unsigned long long nMonStatsTxtRecordCount;      // +0xF60
};

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
D2UnitStrc* INVENTORY_GetFirstItem(const D2InventoryStrc* pInventory);   // 0x0000000140388C10
D2UnitStrc* sub_000000014038AAB0_UnitIsItem(D2UnitStrc* pItem);   // 0x000000014038AAB0
D2UnitStrc* sub_000000014038ABA0_GetNextItem(D2UnitStrc* pItem);   // 0x000000014038ABA0
D2UnitStrc* INVENTORY_GetCursorItem(const D2InventoryStrc* pInventory);   // 0x0000000140388A70
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char*, int);   // 0x000000014034A330
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
D2UnitStrc* sub_0000000140490010(D2UnitStrc* pUnit);   // 0x0000000140490010
D2InventoryStrc* sub_0000000140502C90(D2GameStrc* pGame, unsigned short nMonsterId);   // 0x0000000140502C90

extern int gnCheatItemOwnerId;   // 0x000000014238CF80
extern int gnCheatItemOwnerType;   // 0x000000014238CF84
extern unsigned int gnCheatMonsterCount;   // 0x000000014238CF88
extern short gaCheatMonsters[];   // 0x000000014238CF90
extern int gbCheatItemOnCursor;   // 0x0000000142AA6044
extern int gbCheatItemOwnerless;   // 0x0000000142AA6048

static void PLRMSGCHEATS_FindItemInInventory(D2UnitStrc* pUnit, D2InventoryStrc* pInventory, D2UnitStrc* pItem)
{
    for (D2UnitStrc* pInvItem = INVENTORY_GetFirstItem(pInventory); pInvItem; pInvItem = sub_000000014038ABA0_GetNextItem(pInvItem))
    {
        if (sub_000000014038AAB0_UnitIsItem(pInvItem) == pItem)
        {
            if (pUnit)
            {
#line 1935 "D2Game\\src\\Player\\PlrMsgCheats.cpp"
                gnCheatItemOwnerId = UNITS_GetUnitId(pUnit, __FILE__, __LINE__);
                gnCheatItemOwnerType = UNITS_GetUnitType(pUnit);
            }
            else
            {
                gbCheatItemOwnerless = 1;
            }
            return;
        }
    }

    D2UnitStrc* pCursorItem = INVENTORY_GetCursorItem(pInventory);
    if (pCursorItem && pCursorItem == pItem)
    {
        if (pUnit)
        {
#line 1953 "D2Game\\src\\Player\\PlrMsgCheats.cpp"
            gnCheatItemOwnerId = UNITS_GetUnitId(pUnit, __FILE__, __LINE__);
            gnCheatItemOwnerType = UNITS_GetUnitType(pUnit);
            gbCheatItemOnCursor = 1;
        }
        else
        {
            gbCheatItemOwnerless = 1;
        }
    }
}

static bool PLRMSGCHEATS_InventoryHasItem(D2InventoryStrc* pInventory, D2UnitStrc* pItem)
{
    for (D2UnitStrc* pInvItem = INVENTORY_GetFirstItem(pInventory); pInvItem; pInvItem = sub_000000014038ABA0_GetNextItem(pInvItem))
    {
        if (sub_000000014038AAB0_UnitIsItem(pInvItem) == pItem)
        {
            return true;
        }
    }

    D2UnitStrc* pCursorItem = INVENTORY_GetCursorItem(pInventory);
    return pCursorItem && pCursorItem == pItem;
}

static __forceinline int MonStatsTxtIndex(unsigned char nDataSet, short nMonsterId)
{
#line 963 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(nMonsterId >= 0 && nMonsterId < NarrowCast<int>(DATATBLS_GetDataTables(nDataSet)->nMonStatsTxtRecordCount));
    if (nMonsterId >= 0 && nMonsterId < NarrowCast<int>(DATATBLS_GetDataTables(nDataSet)->nMonStatsTxtRecordCount))
        return nMonsterId;
    return -1;
}

// 0x00000001404192C0
void sub_00000001404192C0_FindItemOwner(D2GameStrc* pGame, D2UnitStrc* pItem)
{
    // non-original: a second name for the game used after the player walk; it moves the assert closures into rcx's
    // home slot as in the original (with pGame used throughout they take r8's and the saves shift).
    D2GameStrc* const pThisGame = pGame;
    gnCheatItemOwnerId = -1;
    gbCheatItemOwnerless = 0;
    gbCheatItemOnCursor = 0;
    gnCheatItemOwnerType = 6;

    for (int i = 0; i < 128; ++i)
    {
        for (D2UnitStrc* pUnit = pGame->pPlayerList[i]; pUnit; pUnit = sub_0000000140490010(pUnit))
        {
#line 1973 "D2Game\\src\\Player\\PlrMsgCheats.cpp"
            PLRMSGCHEATS_FindItemInInventory(pUnit, UNITS_GetInventory(pUnit, __FILE__, __LINE__), pItem);
        }
    }

    if (gbCheatItemOnCursor || gnCheatItemOwnerId != -1 || gnCheatItemOwnerType != 6)
    {
        return;
    }

    for (unsigned int i = 0; i < gnCheatMonsterCount; ++i)
    {
        const short nMonsterId = gaCheatMonsters[i];
        D2InventoryStrc* pInventory = sub_0000000140502C90(pThisGame, MonStatsTxtIndex(pThisGame->nDataSet, nMonsterId));
        if (pInventory && PLRMSGCHEATS_InventoryHasItem(pInventory, pItem))
        {
            gbCheatItemOwnerless = 1;
            gnCheatItemOwnerId = i;
            return;
        }
    }
}
