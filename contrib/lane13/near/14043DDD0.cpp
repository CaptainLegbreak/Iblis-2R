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
    void* p280;                             // 0x280
    char unk0x288[0x2F0 - 0x288];
    int nQuest;                             // 0x2F0
};
typedef int(*SUNIT_IterateCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
int sub_00000001402CA820(D2BitBufferStrc* pQuestFlags, int nQuest, int nState);   // 0x00000001402CA820
// iblis: differs takes the game's quest flag buffer
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState);   // 0x0000000140367AF0
// iblis: differs takes the quest tree's D2QuestDataStrc, the record its definition calls Quest
void sub_000000014036AF00(D2QuestDataStrc* pQuestData);   // 0x000000014036AF00
// iblis: differs called with only the quest record
void SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, D2UnitStrc* pUnit, SUNIT_IterateCallback pfCallback);   // 0x0000000140378CE0
// iblis: differs declared on the quest tree's game and unit types, with the three-argument unit callback it calls
void sub_000000014043DD50();   // 0x000000014043DD50
int sub_000000014043D940(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x000000014043D940

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const long long nBit = (long long)(nQuest * 16) + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}

// Quest message handler: on option 0x52 past the intro, starts init step 1 with its callback. On message 0x4B, runs
// sub_000000014036AF00 and, at init step 2 or 3, unless the player has the quest's state 0 or 4, moves below-3 states to
// state 2, logs state 4 or 5 from the game's quest 17 state 13, and runs sub_000000014043D940 on every player.
// 0x000000014043DDD0
void sub_000000014043DDD0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    const int nMessage = pQuestArg->nMessage;
    if (pQuestArg->nOption == 0x52 && pQuestData->bNotIntro && !pQuestData->nInitNo)
    {
        pQuestData->nInitNo = 1;
        pQuestData->p280 = (void*)sub_000000014043DD50;
    }
    if (nMessage != 0x4B)
        return;
    sub_000000014036AF00(pQuestData);
    if (pQuestData->nInitNo != 2 && pQuestData->nInitNo != 3)
        return;
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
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
    if (sub_00000001402CA820(pQuestControl->pQuestFlags, 17, 13) == 1) { QUESTS_StateDebug(pQuestData, 4);SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_000000014043D940); return; }
QUESTS_StateDebug(pQuestData, 5);
SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_000000014043D940);
}
