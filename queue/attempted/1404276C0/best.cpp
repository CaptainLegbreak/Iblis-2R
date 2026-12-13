// Quest 4: starts the quest for a player who has neither state 0 nor 1 of it while the quest is below step 6, then
// sets state 13 on the game's quest record and refreshes every player.
#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};

struct D2QuestDataStrc;

struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x00
    int bExecuting;                         // 0x08
    int bPickedSet;                         // 0x0C
    D2BitBufferStrc* pQuestFlags;           // 0x10
};

struct D2GameStrc
{
    char unk0x00[0x21D8];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};

struct D2UnitStrc;

struct D2QuestDataStrc
{
    int id;                                 // 0x00
    char unk0x04[0x08 - 0x04];
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x13 - 0x10];
    uint8_t nState;                         // 0x13
    uint8_t nInitNo;                        // 0x14
    char unk0x15[0x1C - 0x15];
    uint8_t nStatusFlags;                   // 0x1C
    char unk0x1D[0x70 - 0x1D];
    uint8_t unk0x70;                        // 0x70
    char unk0x71[0x2F0 - 0x71];
    int nQuest;                             // 0x2F0
    char unk0x2F4[0x310 - 0x2F4];
    D2QuestDataStrc* next;                  // 0x310
};

typedef int(*SUNIT_IterateCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
void sub_000000014033F500(D2GameStrc* pGame, const char* szMessage, int nLength, int nLevel);   // 0x000000014033F500
void sub_0000000140424A50(D2QuestDataStrc* pQuestData);   // 0x0000000140424A50
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState);   // 0x0000000140367AF0
// iblis: differs takes the quest tree's D2QuestDataStrc, the record its definition calls Quest
void SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, D2UnitStrc* pUnit, SUNIT_IterateCallback pfCallback);   // 0x0000000140378CE0
int sub_0000000140423A70(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pData);   // 0x0000000140423A70
// iblis: differs declared with the unit iterator's callback type; its third argument is unused
int sub_0000000140424BA0(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pData);   // 0x0000000140424BA0
// iblis: differs declared with the unit iterator's callback type; its third argument is unused
extern int g_0000000141D70684;   // 0x0000000141D70684

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    D2_ASSERT(pQuestFlags);
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    pQuestFlags->pBuffer[nBit >> 3] |= gnMasks[nBit & 7];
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

// 0x00000001404276C0
void sub_00000001404276C0(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pGame, pPlayer);
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 4);
    if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 0)
        || QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 1)
        || pQuestData->unk0x70
        || pQuestData->nInitNo >= 6)
        return;

    if (g_0000000141D70684)
        sub_000000014033F500(pQuestData->pGame, "Started quest", 13, 4);

    sub_0000000140424A50(pQuestData);
    QUESTS_StateDebug(pQuestData, 7);
    pQuestData->nStatusFlags = 0;
    pQuestData->nState = 5;
    SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, pPlayer, sub_0000000140423A70);

    D2QuestInfoStrc* pQuestControl = pGame->pQuestControl;
    D2_ASSERT(pQuestControl->bPickedSet);
    D2_ASSERT(pQuestControl->pQuestFlags);
    QUESTRECORD_SetQuestState(pQuestControl->pQuestFlags, 4, 13);
    SUNIT_IterateUnitsOfType(pGame, 0, nullptr, sub_0000000140424BA0);
}
