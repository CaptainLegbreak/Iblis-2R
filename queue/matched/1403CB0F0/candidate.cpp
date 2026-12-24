#include "D2Assert.h"
struct StatList;
struct StatRecord;
int BaseStat(StatList*,int,StatRecord*); // 0x000000014020BB00
struct Record_1400DD5D0;
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
struct Unit_140236970;
void* sub_0000000140236970(Unit_140236970* pUnit);   // 0x0000000140236970
struct D2ItemStrc;
struct Unit;
struct Inventory;
Unit*ITEMS_FindQuestItemInInventory(Inventory*pInventory,unsigned code,unsigned char diff);   // 0x00000001402E4180

struct D2GameStrc_1403CB0F0
{
    char aUnknown000[0x104];
    unsigned char nSlot;                    // 0x104
};
struct D2UnitStrc_1403CB0F0
{
    char aUnknown000[0x088];
    StatList* pStats;                       // 0x088
    char aUnknown090[0x0D8 - 0x090];
    D2GameStrc_1403CB0F0* pGame;            // 0x0D8
    char aUnknown0E0[0x1BD - 0x0E0];
    unsigned char nVersion;                 // 0x1BD
};
struct QuestState_1403CB0F0
{
    char aUnknown00[0x06];
    unsigned char nFlags;                   // 0x06
};
struct QuestInfo_1403CB0F0
{
    QuestState_1403CB0F0* pState;           // 0x00
};
struct Quest_1403CB0F0
{
    char aUnknown00[0x14];
    unsigned char nState;                   // 0x14
};

inline int GetStat_1403CB0F0(D2UnitStrc_1403CB0F0* pUnit, int nStat)
{
    Record_1400DD5D0* pRecord = sub_00000001400DD5D0(pUnit->nVersion, nStat);
    if (!pRecord)
        return 0;
    StatList* pStats = pUnit->pStats;
    if (!pStats)
        return 0;
    return BaseStat(pStats, nStat << 16, (StatRecord*)pRecord);
}

inline void* FindItem_1403CB0F0(D2UnitStrc_1403CB0F0* pUnit, int dwCode, unsigned char nSlot)
{
    void* pInventory = sub_0000000140236970((Unit_140236970*)pUnit);
    return ((void*)ITEMS_FindQuestItemInInventory((Inventory*)pInventory, dwCode, nSlot));
}

// Whether the quest has something to say for the unit of class 154: not once its flag 1 is set; before it has started
// always, after that only to a player of level 8 or more who carries the "hdm" item.
// 0x00000001403CB0F0
bool sub_00000001403CB0F0(Quest_1403CB0F0* pQuest, short nClass, D2UnitStrc_1403CB0F0* pPlayer, QuestInfo_1403CB0F0* pInfo)
{
    if (nClass != 154)
        return false;
    D2_ASSERT(pInfo);
    const unsigned char nFlags = pInfo->pState->nFlags;
    if (!(nFlags & 1))
    {
        if (pQuest->nState == 1 && !(nFlags & 2))
            return true;
        if (pPlayer && GetStat_1403CB0F0(pPlayer, 12) >= 8)
        {
            if (FindItem_1403CB0F0(pPlayer, ' mdh', pPlayer->pGame->nSlot))
                return true;
        }
    }
    return false;
}
