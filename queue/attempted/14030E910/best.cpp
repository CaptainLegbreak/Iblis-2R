// Iblis-Codex PLAYER_CreateStartItemStack (1.14d 0x00534C70, Source/D2Game/PLAYER/Player.cpp), made x64.
// D2R takes the start item's record and runs the stat-list part only for its quality 2.
#include "D2Assert.h"

struct D2StatListStrc
{
    char p00[0x1C];
    int flags;                              // 0x1C
    int id;                                 // 0x20
    char p24[0x44];
    D2StatListStrc* next;                   // 0x68
    char p70[0x60];
    D2StatListStrc* last;                   // 0xD0
};
struct D2GameStrc
{
    char p00[0x106];
    unsigned char nVersion;                 // 0x106
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    unsigned int dwClassId;                 // 0x04
    int id;                                 // 0x08
    char p0C[0x7C];
    D2StatListStrc* stats;                  // 0x88
    char p90[0x12D];
    unsigned char tableIndex;               // 0x1BD
};
struct D2CharStatsTxt
{
    char p00[0xB0];
    short wStartSkill;                      // 0xB0
};
struct D2StartItemStrc
{
    char p00[6];
    unsigned char nQuality;                 // 0x06
};
struct Record_14025BCE0
{
    char p00[0x142];
    unsigned char nStackable;               // 0x142
};
struct D2DataTablesStrc
{
    char p00[0x11F0];
    int nSkillsTxtRecordCount;              // 0x11F0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

void sub_0000000140252850(unsigned char nVersion, void* pStatList);   // 0x0000000140252850
// iblis: differs the same record under the type names this unit uses
void STATLIST_FreeStatList(unsigned char nVersion, D2StatListStrc* pList);   // 0x0000000140253270
D2StatListStrc* AllocState(unsigned int nFlags, unsigned int nExpiry, int nUnitType, unsigned int nUnitId);   // 0x0000000140253420
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x0000000140253E30
// iblis: differs the same record under the type names this unit uses
int STATLIST_SetStatValue(unsigned char nVersion, D2StatListStrc* pStatList, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254220
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x0000000140254410
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
int sub_00000001402726B0(D2UnitStrc* pItem);   // 0x00000001402726B0
D2UnitStrc* sub_000000014032D130(D2UnitStrc* pPlayer, int nItemId, D2GameStrc* pGame, int nMode, int nQuality, int nArg6, int nItemLevel);   // 0x000000014032D130
int sub_000000014032D690(D2UnitStrc* pUnit, int nArg);   // 0x000000014032D690

// Statlist.cpp, inlined by LTCG
inline D2StatListStrc* STATLIST_GetStatListFromUnitStateAndFlag(D2UnitStrc* pUnit, int nState, int nFlag)
{
    D2StatListStrc* pStatListEx = pUnit->stats;
    if (pStatListEx && pStatListEx->flags < 0)
    {
        for (D2StatListStrc* p = pStatListEx->last; p; p = p->next)
            if (p->id == nState && (p->flags & nFlag))
                return p;
    }
    return nullptr;
}

// Items.cpp, inlined by LTCG
inline int ITEMS_CheckIfStackable(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4)
    {
        Record_14025BCE0* pRecord = sub_000000014025BCE0(pItem->tableIndex, pItem->dwClassId);
        D2_ASSERT(pRecord);
        return pRecord->nStackable;
    }
    return 0;
}

// 0x000000014030E910
D2UnitStrc* PLAYER_CreateStartItemStack(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2CharStatsTxt* pCharStatsTxt, D2StartItemStrc* pStartItem, int nCount, int nItemId)
{
    if (!pPlayer)
        return nullptr;

    const int nItemLevel = sub_000000014032D690(pPlayer, 0);
    D2UnitStrc* pItem = sub_000000014032D130(pPlayer, nItemId, pGame, 4, pStartItem->nQuality, 1, nItemLevel);
    if (pItem)
    {
        if (pStartItem->nQuality == 2)
        {
            D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitStateAndFlag(pItem, 0, 0x40);
            if (pStatList)
            {
                sub_0000000140252850(pItem->tableIndex, pStatList);
                if (pStatList->flags >= 0)
                    STATLIST_FreeStatList(pGame->nVersion, pStatList);
            }

            if (!nCount && pCharStatsTxt->wStartSkill >= 0)
            {
                D2_ASSERT(pGame->nVersion >= 1 && pGame->nVersion <= 3);
                if (pCharStatsTxt->wStartSkill < g_aDataTables[pGame->nVersion].pDataTables->nSkillsTxtRecordCount)
                {
                    D2StatListStrc* pStartItemStatList = STATLIST_GetStatListFromUnitStateAndFlag(pItem, 0, 0x40);
                    if (!pStartItemStatList)
                    {
                        pStartItemStatList = AllocState(0x40, 0, 4, pItem->id);
                        Merge(pItem, pStartItemStatList, 1);
                    }
                    if (pStartItemStatList)
                        STATLIST_SetStatValue(pGame->nVersion, pStartItemStatList, 107, 1, (unsigned short)pCharStatsTxt->wStartSkill);
                }
            }
        }

        if (ITEMS_CheckIfStackable(pItem))
        {
            const int nMaxStack = sub_00000001402726B0(pItem);
            STATLIST_SetUnitStat(pItem, 70, nMaxStack, 0);
        }
    }
    return pItem;
}
