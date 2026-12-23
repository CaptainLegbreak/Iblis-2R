#include "D2Assert.h"
struct StatList;
struct StatRecord;
int BaseStat(StatList*,int,StatRecord*); // 0x0000000140250EA0
struct Record_1400F94C0;
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
struct Unit_14027D6D0;
void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);   // 0x000000014027D6D0
struct D2ItemStrc;
struct Unit;
struct Inventory;
Unit*ITEMS_FindQuestItemInInventory(Inventory*pInventory,unsigned code,unsigned char diff);   // 0x000000014032D450

struct D2GameStrc_140423350
{
    char aUnknown000[0x104];
    unsigned char nSlot;                    // 0x104
};
struct D2UnitStrc_140423350
{
    char aUnknown000[0x088];
    StatList* pStats;                       // 0x088
    char aUnknown090[0x0D8 - 0x090];
    D2GameStrc_140423350* pGame;            // 0x0D8
    char aUnknown0E0[0x1BD - 0x0E0];
    unsigned char nVersion;                 // 0x1BD
};
struct QuestState_140423350
{
    char aUnknown00[0x06];
    unsigned char nFlags;                   // 0x06
};
struct QuestInfo_140423350
{
    QuestState_140423350* pState;           // 0x00
};
struct Quest_140423350
{
    char aUnknown00[0x14];
    unsigned char nState;                   // 0x14
};

inline int GetStat_140423350(D2UnitStrc_140423350* pUnit, int nStat)
{
    Record_1400F94C0* pRecord = sub_00000001400F94C0(pUnit->nVersion, nStat);
    if (!pRecord)
        return 0;
    StatList* pStats = pUnit->pStats;
    if (!pStats)
        return 0;
    return BaseStat(pStats, nStat << 16, (StatRecord*)pRecord);
}

inline void* FindItem_140423350(D2UnitStrc_140423350* pUnit, int dwCode, unsigned char nSlot)
{
    void* pInventory = sub_000000014027D6D0((Unit_14027D6D0*)pUnit);
    return ((void*)ITEMS_FindQuestItemInInventory((Inventory*)pInventory, dwCode, nSlot));
}

// Whether the quest has something to say for the unit of class 154: not once its flag 1 is set; before it has started
// always, after that only to a player of level 8 or more who carries the "hdm" item.
// 0x0000000140423350
bool sub_0000000140423350(Quest_140423350* pQuest, short nClass, D2UnitStrc_140423350* pPlayer, QuestInfo_140423350* pInfo)
{
    if (nClass != 154)
        return false;
    D2_ASSERT(pInfo);
    const unsigned char nFlags = pInfo->pState->nFlags;
    if (!(nFlags & 1))
    {
        if (pQuest->nState == 1 && !(nFlags & 2))
            return true;
        if (pPlayer && GetStat_140423350(pPlayer, 12) >= 8)
        {
            if (FindItem_140423350(pPlayer, ' mdh', pPlayer->pGame->nSlot))
                return true;
        }
    }
    return false;
}
