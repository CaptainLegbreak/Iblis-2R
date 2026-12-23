#include "D2Assert.h"

// Adds a scroll to a matching book in the unit's inventory, or reads a book or another usable item. The 1.14d
// pairing (ITEMMODE_AddScrollToMatchingBook) covers only the scroll case.

struct D2GameStrc;
struct D2ClientStrc;
struct StatList;
struct D2InventoryStrc;
struct Registry_14028B4C0;

struct D2PlayerDataStrc
{
    char _unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char _unk0x08[0x10 - 0x08];
    D2PlayerDataStrc* pPlayerData;          // 0x10
    char _unk0x18[0x88 - 0x18];
    StatList* pStatList;                    // 0x88
    char _unk0x90[0x1BD - 0x90];
    unsigned char nVersion;                 // 0x1BD
};

struct D2ItemsTxt_140319AA0
{
    char _unk0x000[0x12E];
    short nType;                            // 0x12E
    char _unk0x130[0x142 - 0x130];
    unsigned char bUseable;                 // 0x142
};

struct D2ItemTypesTxt_140319AA0
{
    char _unk0x00[0x13];
    unsigned char bUseable;                 // 0x13
};

struct D2StatChangeEventStrc
{
    D2UnitStrc* pUnit;                      // 0x00
    int nStat;                              // 0x08
    int nValue;                             // 0x0C
};

int IsA(D2UnitStrc* pItem, int nItemType);   // 0x0000000140273980
D2InventoryStrc* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
D2UnitStrc* sub_0000000140287210(D2InventoryStrc* pInventory, D2UnitStrc* pItem);   // 0x0000000140287210
void STATLIST_AddStat(unsigned char nTableIndex, StatList* pStats, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254130
Registry_14028B4C0* sub_000000014028B4C0();   // 0x000000014028B4C0
void sub_00000001400780C0(char* pTarget, const D2StatChangeEventStrc* pEvent);   // 0x00000001400780C0
struct StatRecord;
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250F10(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
void sub_000000014035D530(D2ClientStrc* pClient, D2UnitStrc* pItem, unsigned int nOwnerId, int nStat, int nValue, unsigned short nLayer);   // 0x000000014035D530
void sub_0000000140318040(D2UnitStrc* pOwner, D2UnitStrc* pItem, int nDelta);   // 0x0000000140318040
int sub_00000001403198D0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem);   // 0x00000001403198D0
bool sub_00000001403194A0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem);   // 0x00000001403194A0
D2ItemsTxt_140319AA0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
D2ItemTypesTxt_140319AA0* sub_000000014026DAD0(unsigned char nVersion, int nType);   // 0x000000014026DAD0

inline int STATLIST_GetBaseStat(D2UnitStrc* pUnit, int nStat)
{
    StatList* pStatList = pUnit->pStatList;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStatList, nStat << 16, pRecord);
}

inline D2ClientStrc* SUNIT_GetClient(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}

inline int ITEMS_GetItemType(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4)
    {
        D2ItemsTxt_140319AA0* pRecord = sub_000000014025BCE0(pItem->nVersion, pItem->dwClassId);
        if (pRecord)
            return pRecord->nType;
    }
    return -1;
}

inline bool ITEMS_IsUseable(D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return false;
    D2ItemsTxt_140319AA0* pRecord = sub_000000014025BCE0(pItem->nVersion, pItem->dwClassId);
    D2_ASSERT(pRecord);
    return pRecord->bUseable != 0;
}

inline int ITEMS_IsTypeUseable(D2UnitStrc* pItem)
{
    D2ItemTypesTxt_140319AA0* pType = sub_000000014026DAD0(pItem->nVersion, ITEMS_GetItemType(pItem));
    return pType ? pType->bUseable : 0;
}

// 0x0000000140319AA0
bool ITEMMODE_UseBookOrScroll(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem)
{
    if (IsA(pItem, 22))
    {
        D2UnitStrc* pBook = sub_0000000140287210(sub_000000014027D6D0(pUnit), pItem);
        if (pBook)
        {
            STATLIST_AddStat(pBook->nVersion, pBook->pStatList, 0x46, 1, 0);
            D2StatChangeEventStrc tEvent = { pBook, 0x46, 1 };
            sub_00000001400780C0(((char*)sub_000000014028B4C0()) + 0x5C8, &tEvent);
            const int nQuantity = STATLIST_GetBaseStat(pBook, 0x46);
            sub_000000014035D530(SUNIT_GetClient(pUnit), pBook, 0, 0x46, nQuantity, 0);
            sub_0000000140318040(pUnit, pBook, 1);
        }
        return pBook != nullptr;
    }

    if (IsA(pItem, 18))
    {
        return sub_00000001403198D0(nullptr, pUnit, pItem) != 0;
    }

    if (ITEMS_IsUseable(pItem) && pItem->dwUnitType == 4 && ITEMS_IsTypeUseable(pItem))
    {
        return sub_00000001403194A0(nullptr, pUnit, pItem);
    }

    return false;
}
