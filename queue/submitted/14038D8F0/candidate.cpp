#include "D2Assert.h"
struct D2BitBufferStrc
{
    unsigned char* pBuffer;
};
struct D2QuestDataStrc
{
    int id;                                 // 0x00
    char unk0x04[0x13 - 0x04];
    unsigned char nState;                   // 0x13
    unsigned char nInitNo;                  // 0x14
    char unk0x15[0x310 - 0x15];
    D2QuestDataStrc* next;                  // 0x310
};
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x00
};
struct D2GameStrc
{
    char unk0x00[0x104];
    unsigned char nSlot;                    // 0x104
    char unk0x105[0x106 - 0x105];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x21D8 - 0x107];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
struct StatList;
struct StatRecord;
struct D2UnitStrc
{
    unsigned char reserved[136];
    StatList* stats;                        // 0x88
    unsigned char padding[301];
    unsigned char tableIndex;               // 0x1BD
};
struct Level
{
    char unk0x00[0x1F8];
    int id;                                // 0x1F8
};
struct RoomData
{
    char unk0x00[0x90];
    Level* level;                           // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    RoomData* data;                         // 0x18
};
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer

StatRecord* sub_00000001400F94C0(unsigned char, int); // 0x1400F94C0
int sub_0000000140250EA0(StatList*, int, StatRecord*); // 0x140250EA0

// QUESTRECORD_GetQuestState and QUESTRECORD_SetQuestState, inlined across files by LTCG.
inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    pQuestFlags->pBuffer[nBit >> 3] |= gnMasks[nBit & 7];
}

// STATLIST_UnitGetStatValue: the unit's value of a stat (layer 0), or 0 without a unit, a stat record or a stat list.
inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat)
{
    if (!pUnit)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    if (!pUnit->stats)
        return 0;
    return sub_0000000140250EA0(pUnit->stats, nStat << 16, pRecord);
}

inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuest)
{
    if (!pGame->pQuestControl)
        return nullptr;
    for (D2QuestDataStrc* pQuestData = pGame->pQuestControl->pLastQuest; pQuestData; pQuestData = pQuestData->next)
    {
        if (pQuestData->id == nQuest)
            return pQuestData;
    }
    return nullptr;
}

// Quest 39 unit callback: without state 0, once the player's stat 12 is at least 20 per game slot step (slot + 1),
// sets state 2 while the game's quest 35 is at init step 2, or state 3 while it is at init step 3.
// 0x000000014038D8F0
int sub_000000014038D8F0(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pGame, pPlayer);
    D2_ASSERT(pQuestFlags);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 39, 0))
        return 0;
    if (STATLIST_UnitGetStatValue(pPlayer, 12) < 20 * (pGame->nSlot + 1))
        return 0;
    D2QuestDataStrc* pQuest35 = QUESTS_GetQuestData(pGame, 35);
    if (!pQuest35)
        return 0;
    if (pQuest35->nInitNo == 2)
        QUESTRECORD_SetQuestState(pQuestFlags, 39, 2);
    else if (pQuest35->nInitNo == 3)
        QUESTRECORD_SetQuestState(pQuestFlags, 39, 3);
    return 0;
}
