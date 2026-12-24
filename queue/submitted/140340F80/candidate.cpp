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
D2BitBufferStrc* sub_00000001402C4E80(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001402C4E80
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
void IteratePlayers(D2QuestDataStrc* pQuestData, int nState, int nUnused, SUNIT_IterateCallback pfCallback, bool bFlag);   // 0x000000014031C510
// iblis: differs declared on the quest tree's D2QuestDataStrc, with the unit iterator's callback type it passes on
struct QuestGame_14031BB80;
void QUESTS_StateDebug(QuestGame_14031BB80* pGame, const char* szMessage);   // 0x000000014031BB80
// iblis: differs the state logger paired with this address is inlined here; this is the function it calls
void FormatText_140093210(char* szBuffer, const char* szFormat, ...);   // 0x0000000140093210
// iblis: differs a formatter whose arguments vary
struct QuestState_14031BB80
{
    int nQuestId;                           // 0x00
    QuestGame_14031BB80* pGame;                              // 0x08
    char unk0x10[0x14 - 0x10];
    unsigned char nState;                   // 0x14
};
// inlined here (its source is refs/d2r95032/140367AF0.cpp; the length and the level are gone in this build)
__forceinline void QUESTS_StateDebug_Inline(D2QuestDataStrc* pQuest, int nState)
{
    QuestState_14031BB80* pQuestData = reinterpret_cast<QuestState_14031BB80*>(pQuest);
    char szMessage[128];
    pQuestData->nState = static_cast<unsigned char>(nState);
    FormatText_140093210(szMessage, "changing state to %d\n", nState);
    QUESTS_StateDebug(pQuestData->pGame, szMessage);
}
// iblis: differs takes the quest tree's D2QuestDataStrc, the record its definition calls Quest
void SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, D2UnitStrc* pUnit, SUNIT_IterateCallback pfCallback);   // 0x000000014032D5F0
// iblis: differs declared on the quest tree's game and unit types, with the three-argument unit callback it calls
int sub_0000000140340B10(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x0000000140340B10
// iblis: differs declared with the unit iterator's callback type; its third argument is unused
int sub_0000000140340DF0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x0000000140340DF0
struct State_140340EA0;
bool sub_0000000140340EA0(State_140340EA0* pState);   // 0x0000000140340EA0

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
// 0x0000000140340F80
void sub_0000000140340F80(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    if (pQuestArg->nEvent != 0x200)
        return;
    if (pQuestArg->nOption == 0x4EA9)
    {
        if (!pQuestData->bNotIntro)
            return;
        QUESTS_StateDebug_Inline(pQuestData, 2);
        pQuestData->bA6 = true;
        if (!pQuestData->bA8)
            pQuestData->bA7 = true;
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_0000000140340DF0);
        return;
    }
    if (pQuestArg->nOption != 0x4EB4)
        return;
    pQuestData->nStatusFlags = 0;
    IteratePlayers(pQuestData, pQuestData->nState, 0, sub_0000000140340B10, true);
    D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pQuestData->pGame, pQuestArg->pPlayer);
    D2_ASSERT(pQuestFlags);
    QUESTRECORD_SetQuestState(pQuestFlags, 38, 4);
    pQuestFlags = sub_00000001402C4E80(pQuestData->pGame, pQuestArg->pPlayer);
    D2_ASSERT(pQuestFlags);
    if (!QUESTRECORD_GetQuestState(pQuestFlags, 38, 13))
    {
        if (pQuestData->bNotIntro)
            return;
        pQuestFlags = sub_00000001402C4E80(pQuestData->pGame, pQuestArg->pPlayer);
        D2_ASSERT(pQuestFlags);
        if (!QUESTRECORD_GetQuestState(pQuestFlags, 38, 1))
            return;
    }
    QUESTS_StateDebug_Inline(pQuestData, 5);
    sub_0000000140340EA0((State_140340EA0*)pQuestData);
}
