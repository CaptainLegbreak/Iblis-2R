// Quest 4: starts the quest for a player who has neither state 0 nor 1 of it while the quest is below step 6, then
// sets state 13 on the game's quest record and refreshes every player.
#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2BitBufferStrc
{
    uint8_t* pBuffer; // 0x00
};

struct D2QuestDataStrc;

struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;  // 0x00
    int bExecuting;               // 0x08
    int bPickedSet;               // 0x0C
    D2BitBufferStrc* pQuestFlags; // 0x10
};

struct D2GameStrc
{
    char unk0x00[0x21D8];
    D2QuestInfoStrc* pQuestControl; // 0x21D8
};

struct D2UnitStrc;

struct D2QuestDataStrc
{
    int id; // 0x00
    char unk0x04[0x08 - 0x04];
    D2GameStrc* pGame; // 0x08
    char unk0x10[0x13 - 0x10];
    uint8_t nState;  // 0x13
    uint8_t nInitNo; // 0x14
    char unk0x15[0x1C - 0x15];
    uint8_t nStatusFlags; // 0x1C
    char unk0x1D[0x70 - 0x1D];
    uint8_t unk0x70; // 0x70
    char unk0x71[0x2F0 - 0x71];
    int nQuest; // 0x2F0
    char unk0x2F4[0x310 - 0x2F4];
    D2QuestDataStrc* next; // 0x310
};

typedef int (*SUNIT_IterateCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

D2BitBufferStrc* sub_00000001402C4E80(D2GameStrc* pGame, D2UnitStrc* pPlayer); // 0x00000001402C4E80
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
void QUESTS_StateDebug(D2GameStrc* pGame, const char* szMessage);   // 0x000000014031BB80
// iblis: differs the state logger paired with this address is inlined here; this is the function it calls
void FormatText_140093210(char* szBuffer, const char* szFormat, ...);   // 0x0000000140093210
// iblis: differs a formatter whose arguments vary
struct QuestState_14031BB80
{
    int nQuestId;                           // 0x00
    D2GameStrc* pGame;                              // 0x08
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
struct QuestData;
void sub_00000001403CC840(QuestData* pQuest);   // 0x00000001403CC840

// iblis: differs takes the quest tree's D2QuestDataStrc, the record its definition calls Quest
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc*, int, void*, int(*)(D2GameStrc*,D2UnitStrc*,void*));   // 0x000000014032D5F0
int sub_00000001403CB810(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pData);                                        // 0x00000001403CB810
// iblis: differs declared with the unit iterator's callback type; its third argument is unused
int sub_00000001403CC990(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pData); // 0x00000001403CC990
// iblis: differs declared with the unit iterator's callback type; its third argument is unused

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = {1, 2, 4, 8, 16, 32, 64, 128};
    D2_ASSERT(pQuestFlags);
    int nBitLocal = nQuest * 16 + nState;
    int& nBit = nBitLocal;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = {1, 2, 4, 8, 16, 32, 64, 128};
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

// 0x00000001403CF610
void sub_00000001403CF610(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pGame, pPlayer);
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 4);
    if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 0) || QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 1) || pQuestData->unk0x70 || pQuestData->nInitNo >= 6)
        return;

    
        QUESTS_StateDebug(pQuestData->pGame, "Started quest");

    sub_00000001403CC840((QuestData*)pQuestData);
    QUESTS_StateDebug_Inline(pQuestData, 7);
    pQuestData->nStatusFlags = 0;
    pQuestData->nState = 5;
    ((void (*)(D2GameStrc*, int, D2UnitStrc*, int(*)(D2GameStrc*,D2UnitStrc*,void*)))SUNIT_IterateUnitsOfType)(pQuestData->pGame, 0, pPlayer, sub_00000001403CB810);

    D2QuestInfoStrc* pQuestControl = pGame->pQuestControl;
    D2_ASSERT(pQuestControl->bPickedSet);
    D2_ASSERT(pQuestControl->pQuestFlags);
    QUESTRECORD_SetQuestState(pQuestControl->pQuestFlags, 4, 13);
    ((void (*)(D2GameStrc*, int, D2UnitStrc*, int(*)(D2GameStrc*,D2UnitStrc*,void*)))SUNIT_IterateUnitsOfType)(pGame, 0, nullptr, sub_00000001403CC990);
}
