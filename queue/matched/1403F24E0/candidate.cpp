#include "D2Assert.h"
typedef unsigned char uint8_t;
struct D2UnitStrc;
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
struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x18 - 0x08];
    D2UnitStrc* pPlayer;                    // 0x18
    char unk0x20[0x28 - 0x20];
    int nMessage;                           // 0x28
    char unk0x2C[0x30 - 0x2C];
    int nOption;                            // 0x30
};
struct D2QuestDataStrc
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x11 - 0x10];
    bool bNotIntro;                         // 0x11
    char unk0x12[0x13 - 0x12];
    uint8_t nState;                         // 0x13
    uint8_t nInitNo;                        // 0x14
    char unk0x15[0x1C - 0x15];
    uint8_t nStatusFlags;                   // 0x1C
    char unk0x1D[0x280 - 0x1D];
    void* pfCallback;                             // 0x280
    char unk0x288[0x2F0 - 0x288];
    int nQuest;                             // 0x2F0
};
typedef int(*SUNIT_IterateCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);
D2BitBufferStrc* sub_00000001402C4E80(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001402C4E80
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
int sub_0000000140281330(D2BitBufferStrc* pQuestFlags, int nQuest, int nState);   // 0x0000000140281330
// iblis: differs takes the game's quest flag buffer
struct QuestGame_14031BB80;
void QUESTS_StateDebug(QuestGame_14031BB80* pGame, const char* szMessage);   // 0x000000014031BB80
// iblis: differs the state logger paired with this address is inlined here; this is the function it calls
void FormatText_140093210(char* szBuffer, const char* szFormat, ...);   // 0x0000000140093210
// iblis: differs a formatter whose arguments vary
struct QuestState_14031BB80
{
    int nQuestId;                           // 0x00
    QuestGame_14031BB80* pGame;             // 0x08
    char unk0x10[0x4];
    unsigned char nState;                   // 0x14
};
// Inlined here: it had its own body in build 95032.
__forceinline void QUESTS_SetState_Inline(D2QuestDataStrc* pQuest, int nState)
{
    QuestState_14031BB80* pQuestData = reinterpret_cast<QuestState_14031BB80*>(pQuest);
    char szMessage[128];
    pQuestData->nState = static_cast<unsigned char>(nState);
    FormatText_140093210(szMessage, "changing state to %d\n", nState);
    QUESTS_StateDebug(pQuestData->pGame, szMessage);
}
void sub_000000014031FB10(D2QuestDataStrc* pQuestData);   // 0x000000014031FB10
// iblis: differs called with only the quest record
void SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, D2UnitStrc* pUnit, SUNIT_IterateCallback pfCallback);   // 0x000000014032D5F0
// iblis: differs declared on the quest tree's game and unit types, with the three-argument unit callback it calls
struct Quest;
struct Event;
void sub_00000001403F2460(Quest* pQuest, Event* pEvent);   // 0x00000001403F2460
int sub_00000001403F2050(D2GameStrc* pGame, D2UnitStrc* pUnit, long long nUnused);   // 0x00000001403F2050

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const long long nBit = (long long)(nQuest * 16) + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}

// Quest message handler: on option 0x52 past the intro, starts init step 1 with its callback. On message 0x4B, runs
// sub_000000014031FB10 and, at init step 2 or 3, unless the player has the quest's state 0 or 4, moves below-3 states to
// state 2, logs state 4 or 5 from the game's quest 17 state 13, and runs sub_00000001403F2050 on every player.
// 0x00000001403F24E0
void sub_00000001403F24E0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    const int nMessage = pQuestArg->nMessage;
    if (pQuestArg->nOption == 0x52 && pQuestData->bNotIntro && !pQuestData->nInitNo)
    {
        pQuestData->nInitNo = 1;
        pQuestData->pfCallback = (void*)sub_00000001403F2460;
    }
    if (nMessage != 0x4B)
        return;
    sub_000000014031FB10(pQuestData);
    if (pQuestData->nInitNo != 2 && pQuestData->nInitNo != 3)
        return;
    D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pQuestArg->pGame, pQuestArg->pPlayer);
    const int nQuest = pQuestData->nQuest;
    D2_ASSERT(pQuestFlags);
    if (QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 0) || QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 4))
        return;
    if (pQuestData->nState < 3)
    {
        pQuestData->nStatusFlags = 0;
        pQuestData->nState = 2;
    }
    D2QuestInfoStrc* pQuestControl = pQuestArg->pGame->pQuestControl;
    D2_ASSERT(pQuestControl->bPickedSet);
    if (sub_0000000140281330(pQuestControl->pQuestFlags, 17, 13) == 1)
        QUESTS_SetState_Inline(pQuestData, 4);
    else
        QUESTS_SetState_Inline(pQuestData, 5);
    SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, reinterpret_cast<SUNIT_IterateCallback>(sub_00000001403F2050));
}
