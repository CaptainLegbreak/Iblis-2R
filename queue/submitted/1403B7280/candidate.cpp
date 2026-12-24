#include "D2Assert.h"
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};
struct D2QuestInfoStrc
{
    char unk0x00[0x0C];
    int bPickedSet;                         // 0x0C
    D2BitBufferStrc* pQuestFlags;           // 0x10
};
struct D2GameStrc
{
    char unk0x00[0x21D8];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int id;                                 // 0x08
};
struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x10 - 0x08];
    D2UnitStrc* pTarget;                    // 0x10
    D2UnitStrc* pPlayer;                    // 0x18
    char unk0x20[0x30 - 0x20];
    uint16_t nOption;                       // 0x30
};
struct D2QuestGUIDStrc
{
    int dwPlayerGUIDs[32];                  // 0x00
    uint16_t nGUIDCount;                    // 0x80
};
struct D2QuestDataStrc
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x1C - 0x10];
    uint8_t nStatusFlags;                   // 0x1C
    char unk0x1D[0x1E8 - 0x1D];
    D2QuestGUIDStrc players;           // 0x1E8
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
void sub_0000000140320230(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pTarget);   // 0x0000000140320230
int sub_00000001403B7170(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pData);   // 0x00000001403B7170
// iblis: differs declared with the unit iterator's callback type; its third argument is unused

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

inline void QUESTRECORD_ClearQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    pQuestFlags->pBuffer[nBit >> 3] &= ~gnQuestStateMasks[nBit & 7];
}

inline int GetId(D2UnitStrc* pUnit) { return pUnit ? pUnit->id : -1; }
inline void QUESTS_AddPlayerGUID(D2QuestGUIDStrc* pGUIDs, int nGUID)
{
    if (pGUIDs->nGUIDCount >= 32)
        return;
    for (int i = 0; i < pGUIDs->nGUIDCount; ++i)
    {
        if (pGUIDs->dwPlayerGUIDs[i] == nGUID)
            return;
    }
    pGUIDs->dwPlayerGUIDs[pGUIDs->nGUIDCount] = nGUID;
    ++pGUIDs->nGUIDCount;
}

// Quest 13 options 0x1A3 to 0x1AD: once the player's quest has state 1, it (after state 13 first moves every player
// to state 13 and sets it on the game's quest record, logging state 3) adds the player to the quest's list and
// moves the player from state 1 to state 0 (done). Then it updates the player's quest display.
// 0x00000001403B7280
void sub_00000001403B7280(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    if ((uint16_t)(pQuestArg->nOption - 0x1A3) > 10)
        return;
    D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pQuestArg->pGame, pQuestArg->pPlayer);
    D2_ASSERT(pQuestFlags);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 13, 1))
    {
        if (QUESTRECORD_GetQuestState(pQuestFlags, 13, 13))
        {
            pQuestData->nStatusFlags = 0;
            IteratePlayers(pQuestData, 13, 0, sub_00000001403B7170, true);
            D2QuestInfoStrc* pQuestControl = pQuestData->pGame->pQuestControl;
            D2_ASSERT(pQuestControl->bPickedSet);
            D2_ASSERT(pQuestControl->pQuestFlags);
            QUESTRECORD_SetQuestState(pQuestControl->pQuestFlags, 13, 13);
            QUESTS_StateDebug_Inline(pQuestData, 3);
        }
        unsigned int nGUID = -1;
        if (pQuestArg->pPlayer)
            nGUID = pQuestArg->pPlayer->id;
        QUESTS_AddPlayerGUID(&pQuestData->players, nGUID);
        QUESTRECORD_SetQuestState(pQuestFlags, 13, 0);
        QUESTRECORD_ClearQuestState(pQuestFlags, 13, 1);
    }
    sub_0000000140320230(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
}
