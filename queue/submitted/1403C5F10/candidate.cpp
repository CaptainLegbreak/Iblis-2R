#include "D2Assert.h"

struct D2ItemsTxt
{
    char _unk0x00[0x9A];
    short wCurseState[2];                   // 0x9A
};

struct D2DataTablesStrc
{
    char _unk0x00[0x2D0];
    int nStatesTxtRecordCount;              // 0x2D0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* unused;                           // 0x08
};

struct D2StatListStrc
{
    char _unk0x00[0x1C];
    int nFlags;                             // 0x1C
};

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                 // 0x106
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char _unk0x08[0x1BD - 0x08];
    unsigned char nDataSet;                 // 0x1BD
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
D2ItemsTxt* sub_000000014025BCE0(unsigned char nDataSet, unsigned nItemId);   // 0x000000014025BCE0
// iblis: differs the same object, seen through the types this unit names
D2StatListStrc* sub_0000000140254A60(D2UnitStrc* pUnit, int nState);   // 0x0000000140254A60
// iblis: differs the same object, seen through the types this unit names
void sub_0000000140252850(unsigned char nDataSet, void* pStatList);   // 0x0000000140252850
void STATLIST_FreeStatList(unsigned char nDataSet, D2StatListStrc* pStatList);   // 0x0000000140253270
// iblis: differs the same object, seen through the types this unit names
unsigned sub_000000014029D380(D2UnitStrc* pUnit, int nState);   // 0x000000014029D380
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int bSet);   // 0x000000014029D1C0
bool sub_00000001403C5170(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem);   // 0x00000001403C5170

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet)
{
    D2_ASSERT(nDataSet >= 1 && nDataSet <= 3);
    return g_aDataTables[nDataSet].pDataTables;
}

inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    int nClassId = -1;
    if (pUnit)
    {
        nClassId = pUnit->dwClassId;
    }
    return nClassId;
}

inline unsigned char UNITS_GetDataSet(D2UnitStrc* pUnit)
{
    if (!pUnit)
    {
        return 0;
    }
    return pUnit->nDataSet;
}

// Antidote and thawing potions: ends the curse states the item record names.
// After Iblis-Codex's SKILLITEM_pSpell06_AntidoteThawingPotion.
// 0x00000001403C5F10
bool SKILLITEM_pSpell06_AntidoteThawingPotion(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem)
{
    D2ItemsTxt* pItemsTxtRecord = sub_000000014025BCE0(pGame->nDataSet, UNITS_GetClassId(pItem));
    if (!pItemsTxtRecord)
    {
        return false;
    }

    bool bChanged = false;
    for (const short& nState : pItemsTxtRecord->wCurseState)
    {
        if (nState >= 1 && nState < DATATBLS_GetDataTables(pGame->nDataSet)->nStatesTxtRecordCount)
        {
            D2StatListStrc* pStatList = sub_0000000140254A60(pUnit, nState);
            if (pStatList)
            {
                sub_0000000140252850(UNITS_GetDataSet(pUnit), pStatList);
                if (pStatList->nFlags >= 0)
                {
                    STATLIST_FreeStatList(pGame->nDataSet, pStatList);
                }
            }
            if (sub_000000014029D380(pUnit, nState))
            {
                sub_000000014029D1C0(pUnit, nState, 0);
            }
            bChanged = true;
        }
    }
    return sub_00000001403C5170(pGame, pUnit, pItem) || bChanged;
}
