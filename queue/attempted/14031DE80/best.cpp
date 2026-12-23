#include "D2Assert.h"

// Changes an item's quantity (stat 70) by a delta, reports it to the owner's client, and keeps the owner's skills
// that the item grants (charges, books) in step: when the last of a stacked item in use goes, its skills go too.

struct D2GameStrc;
struct D2ClientStrc;
struct StatList;
struct StatRecord;
struct Registry_14028B4C0;

struct D2PlayerDataStrc
{
    char _unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};

struct D2ItemDataStrc
{
    char _unk0x00[0x55];
    unsigned char nBodyLoc;                 // 0x55
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x0C - 0x04];
    int dwItemMode;                         // 0x0C
    union
    {
        D2PlayerDataStrc* pPlayerData;      // 0x10
        D2ItemDataStrc* pItemData;          // 0x10
    };
    char _unk0x18[0x88 - 0x18];
    StatList* pStatList;                    // 0x88
    char _unk0x90[0x1BD - 0x90];
    unsigned char nVersion;                 // 0x1BD
};

struct D2StatChangeEventStrc
{
    D2UnitStrc* pUnit;                      // 0x00
    int nStat;                              // 0x08
    int nValue;                             // 0x0C
};

StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250F10(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
void STATLIST_AddStat(unsigned char nTableIndex, StatList* pStats, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254130
Registry_14028B4C0* sub_000000014028B4C0();   // 0x000000014028B4C0
void sub_00000001400780C0(char* pTarget, const D2StatChangeEventStrc* pEvent);   // 0x00000001400780C0
void sub_000000014035D530(D2ClientStrc* pClient, D2UnitStrc* pItem, unsigned int nOwnerId, int nStat, int nValue, unsigned short nLayer);   // 0x000000014035D530
void sub_0000000140318040(D2UnitStrc* pOwner, D2UnitStrc* pItem, int nDelta);   // 0x0000000140318040
void sub_0000000140318140(unsigned char nTableIndex, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nMode);   // 0x0000000140318140
void sub_0000000140318430(D2UnitStrc* pUnit, D2UnitStrc* pItem);   // 0x0000000140318430

inline int STATLIST_GetBaseStat(D2UnitStrc* pUnit, int nStat)
{
    if (!pUnit)
        return 0;
    StatList* pStatList = pUnit->pStatList;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStatList, nStat << 16, pRecord);
}

inline bool ITEMS_IsInUse(D2UnitStrc* pItem)
{
    bool bInUse = false;
    if (pItem)
    {
        if (pItem->dwItemMode == 2)
            bInUse = true;
        else if (pItem->dwItemMode == 0 && pItem->dwUnitType == 4)
        {
            D2ItemDataStrc* pItemData = pItem->pItemData;
            if (pItemData && !pItemData->nBodyLoc)
                bInUse = true;
        }
    }
    return bInUse;
}

inline void STATLIST_AddUnitStat(D2UnitStrc* pUnit, int nStat, int nValue, unsigned short nLayer)
{
    D2_ASSERT(pUnit);
    STATLIST_AddStat(pUnit->nVersion, pUnit->pStatList, nStat, nValue, nLayer);
    if (nValue > 0)
    {
        D2StatChangeEventStrc tEvent = { pUnit, nStat, nValue };
        sub_00000001400780C0(((char*)sub_000000014028B4C0()) + 0x5C8, &tEvent);
    }
}

inline D2ClientStrc* SUNIT_GetClient(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}

// 0x000000014031DE80
void ITEMS_ChangeQuantity(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nDelta)
{
    const int nQuantity = STATLIST_GetBaseStat(pItem, 70);
    const int nNewQuantity = nQuantity + nDelta;
    const bool bInUse = ITEMS_IsInUse(pItem);
    if (nQuantity > 0 && nNewQuantity <= 0 && bInUse)
    {
        D2_ASSERT(pUnit);
        D2_ASSERT(pItem);
        if (pUnit->dwUnitType == 0)
        {
            sub_0000000140318140(pUnit->nVersion, pUnit, pItem, 0);
        }
    }

    if (nDelta)
    {
        STATLIST_AddUnitStat(pItem, 70, nDelta, 0);
    }

    sub_000000014035D530(SUNIT_GetClient(pUnit), pItem, 0, 70, nNewQuantity, 0);

    if (bInUse && nNewQuantity > 0)
    {
        if (nQuantity > 0)
        {
            sub_0000000140318040(pUnit, pItem, nDelta);
        }
        else
        {
            sub_0000000140318430(pUnit, pItem);
        }
    }
}
