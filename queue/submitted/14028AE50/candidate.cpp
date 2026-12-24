// After Iblis-Codex's ITEMS_SetBonusStatList (1.14d, Source/D2Common/ITEMS/ItemMods.cpp).
// The helpers defined inline have no call here: the link inlined them.
#include "D2Assert.h"

struct D2ItemDataStrc
{
    int dwQualityNo;                        // 0x00
    char unk0x04[0x30];
    int nValue34;                        // 0x34
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    char unk0x0C[0x04];
    D2ItemDataStrc* pItemData;              // 0x10
    char unk0x18[0x1A5];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
    int dwStateNo;                          // 0x20
};
struct StatList;
struct StatRecord;
struct List;
struct Unit_14020EC20;
struct Entry_14020EC20;
struct Record_14008A1A0
{
    char unk0x00[0x30];
    short wUnk30;                           // 0x30
};
struct D2DataTablesStrc
{
    char unk0x0000[0x1390];
    unsigned long long nRecords_13A8; // 0x1390
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
extern const int g_000000014156F848[6];   // 0x000000014156F848

Record_14008A1A0* sub_000000014008A1A0(unsigned char nVersion, int nId);   // 0x000000014008A1A0
Entry_14020EC20* sub_000000014020EC20(Unit_14020EC20* pUnit, int nState);   // 0x000000014020EC20
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nStat);   // 0x00000001400DD5D0
int BaseStat(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB00
void sub_000000014020EB10(unsigned char nVersion, D2StatListStrc* pStatList);   // 0x000000014020EB10
void STATLIST_AddStat(unsigned char nTableIndex, StatList* pStats, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E2F0
void ITEMMODS_UpdateFullSetBoni(D2UnitStrc* pUnit, D2UnitStrc* pItem, int nState);   // 0x0000000140287050
D2StatListStrc* FOG_AllocPool(unsigned int nFlags, unsigned int nExpiry, int nUnitType, unsigned int nUnitId);   // 0x000000014020D7D0
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x000000014020DFF0
void sub_000000014020D2B0(unsigned char nVersion, void* pStatList);   // 0x000000014020D2B0
void STATLIST_FreeStatList(unsigned char nVersion, List* pList);   // 0x000000014020D610

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline int ITEMS_GetItemQuality(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->dwQualityNo;
    return 2;
}
inline int ITEMS_IsMagSetRarUniCrfOrTmp(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
    {
        switch (pItem->pItemData->dwQualityNo)
        {
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            return 1;
        }
    }
    return 0;
}
inline int ITEMS_GetFileIndex(D2UnitStrc* pItem)
{
    return pItem->pItemData->nValue34;
}
inline int STATLIST_GetStatValue(unsigned char nVersion, D2StatListStrc* pStatList, int nStat, unsigned short nLayer)
{
    StatRecord* pRecord = sub_00000001400DD5D0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return BaseStat((StatList*)pStatList, (nStat << 16) + nLayer, pRecord);
}
inline void STATLIST_SetState(D2StatListStrc* pStatList, int nState)
{
    if (pStatList)
        pStatList->dwStateNo = nState;
}
inline void STATLIST_FreeStatListIfOwned(unsigned char nVersion, D2StatListStrc* pStatList)
{
    if (pStatList && pStatList->dwFlags >= 0)
        STATLIST_FreeStatList(nVersion, (List*)pStatList);
}

// Adds the set bonus stat list for a set item a unit equips (nUpdateMode 0) or takes it off (1).
// 0x000000014028AE50
int ITEMS_SetBonusStatList(D2UnitStrc* pUnit, D2UnitStrc* pItem, int nUpdateMode)
{
    if (nUpdateMode > 1)
        return 0;

    if (!pUnit || !pItem || (!pItem ? 6 : pItem->dwUnitType) != 4 || ITEMS_GetItemQuality(pItem) != 5)
        return 0;

    if ((!pUnit ? 6 : pUnit->dwUnitType) == 4 && ITEMS_IsMagSetRarUniCrfOrTmp(pUnit))
        return 0;

    Record_14008A1A0* pSetItemsTxtRecord = sub_000000014008A1A0(pUnit->nItemsTxtVersion, ITEMS_GetFileIndex(pItem));
    if (!pSetItemsTxtRecord)
        return 0;

    const int nValue = pSetItemsTxtRecord->wUnk30;
    const unsigned char nVersion = pUnit->nItemsTxtVersion;
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    if (nValue < 0 || (unsigned long long)nValue >= pDataTables->nRecords_13A8)
        return 0;

    int nIndex = -1;
    D2StatListStrc* pStatList;
    int nState;
    int i = 0;
    for (;;)
    {
        if (!(i < 6))
            break;
        nState = g_000000014156F848[i];
        pStatList = (D2StatListStrc*)sub_000000014020EC20((Unit_14020EC20*)pUnit, nState);
        if (pStatList)
        {
            if (nValue == STATLIST_GetStatValue(nVersion, pStatList, 0x47, 0))
            {
                if (nUpdateMode == 0)
                    sub_000000014020EB10(nVersion, pStatList);
                goto update;
            }
        }
        else if (nIndex < 0)
        {
            nIndex = i;
        }
        ++i;
    }

    if (nUpdateMode == 1)
        return 0;
    if (nIndex < 0)
        return 0;

    nState = g_000000014156F848[nIndex];
    pStatList = FOG_AllocPool(0, 0, !pItem ? 6 : pItem->dwUnitType, pItem->dwUnitId);
    Merge(pUnit, pStatList, 1);
    STATLIST_SetState(pStatList, nState);

update:
    switch (nUpdateMode)
    {
    case 0:
        STATLIST_AddStat(nVersion, (StatList*)pStatList, 0x47, nValue, 0);
        ITEMMODS_UpdateFullSetBoni(pUnit, pItem, nState);
        break;

    case 1:
        sub_000000014020D2B0(pUnit->nItemsTxtVersion, pStatList);
        STATLIST_FreeStatListIfOwned(nVersion, pStatList);
        break;
    }

    return 1;
}
