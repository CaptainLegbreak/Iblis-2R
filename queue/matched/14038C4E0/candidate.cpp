#include "D2Assert.h"
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
struct D2GameStrc;
struct D2UnitStrc;
struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};
struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x18 - 0x08];
    D2UnitStrc* pPlayer;                    // 0x18
    char unk0x20[0x28 - 0x20];
    uint16_t nEvent;                        // 0x28
    char unk0x2A[0x30 - 0x2A];
    uint16_t nOption;                       // 0x30
};
struct D2QuestDataStrc
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x11 - 0x10];
    bool bNotIntro;                         // 0x11
    char unk0x12[0x13 - 0x12];
    uint8_t nState;                         // 0x13
    char unk0x14[0x1C - 0x14];
    uint8_t nStatusFlags;                   // 0x1C
    char unk0x1D[0xA6 - 0x1D];
    bool bA6;                               // 0xA6
    bool bA7;                               // 0xA7
    bool bA8;                               // 0xA8
};
typedef int(*SUNIT_IterateCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
void IteratePlayers(D2QuestDataStrc* pQuestData, int nState, int nUnused, SUNIT_IterateCallback pfCallback, bool bFlag);   // 0x0000000140367870
// iblis: differs declared on the quest tree's D2QuestDataStrc, with the unit iterator's callback type it passes on
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState);   // 0x0000000140367AF0
// iblis: differs takes the quest tree's D2QuestDataStrc, the record its definition calls Quest
void SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, D2UnitStrc* pUnit, SUNIT_IterateCallback pfCallback);   // 0x0000000140378CE0
// iblis: differs declared on the quest tree's game and unit types, with the three-argument unit callback it calls
int sub_000000014038C0C0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x000000014038C0C0
// iblis: differs declared with the unit iterator's callback type; its third argument is unused
int sub_000000014038C3A0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x000000014038C3A0
struct State_14038C450;
bool sub_000000014038C450(State_14038C450* pState);   // 0x000000014038C450

static const int gnQuestStateMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnQuestStateMasks[nBit & 7]) != 0;
}

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    pQuestFlags->pBuffer[nBit >> 3] |= gnQuestStateMasks[nBit & 7];
}

// Quest 38 event handler for event 0x200. Command 0x4EA9 past the intro logs state 2, raises 0xA6 (and 0xA7 unless
// 0xA8 is set) and visits every player. Command 0x4EB4 reruns the current state for every player, sets the
// player's quest 38 state 4, and when state 13 is set (or, before the intro, state 1) logs state 5 and finishes.
// 0x000000014038C4E0
void sub_000000014038C4E0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    if (pQuestArg->nEvent != 0x200)
        return;
    if (pQuestArg->nOption == 0x4EA9)
    {
        if (!pQuestData->bNotIntro)
            return;
        QUESTS_StateDebug(pQuestData, 2);
        pQuestData->bA6 = true;
        if (!pQuestData->bA8)
            pQuestData->bA7 = true;
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_000000014038C3A0);
        return;
    }
    if (pQuestArg->nOption != 0x4EB4)
        return;
    pQuestData->nStatusFlags = 0;
    IteratePlayers(pQuestData, pQuestData->nState, 0, sub_000000014038C0C0, true);
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestData->pGame, pQuestArg->pPlayer);
    D2_ASSERT(pQuestFlags);
    QUESTRECORD_SetQuestState(pQuestFlags, 38, 4);
    pQuestFlags = sub_000000014030DF30(pQuestData->pGame, pQuestArg->pPlayer);
    D2_ASSERT(pQuestFlags);
    if (!QUESTRECORD_GetQuestState(pQuestFlags, 38, 13))
    {
        if (pQuestData->bNotIntro)
            return;
        pQuestFlags = sub_000000014030DF30(pQuestData->pGame, pQuestArg->pPlayer);
        D2_ASSERT(pQuestFlags);
        if (!QUESTRECORD_GetQuestState(pQuestFlags, 38, 1))
            return;
    }
    QUESTS_StateDebug(pQuestData, 5);
    sub_000000014038C450((State_14038C450*)pQuestData);
}
