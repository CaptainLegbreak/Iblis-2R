#include "D2Assert.h"
typedef unsigned char uint8_t;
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
    int nMessage;                           // 0x28 (compared here as a 32-bit value)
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
    char unk0x1D[0xA7 - 0x1D];
    bool bA7;                               // 0xA7
    bool bA8;                               // 0xA8
    bool bA9;                               // 0xA9
    char unk0xAA[0x2F0 - 0xAA];
    int nQuest;                             // 0x2F0
};
typedef int(*SUNIT_IterateCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState);   // 0x0000000140367AF0
// iblis: differs takes the quest tree's D2QuestDataStrc, the record its definition calls Quest
void SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, D2UnitStrc* pUnit, SUNIT_IterateCallback pfCallback);   // 0x0000000140378CE0
// iblis: differs declared on the quest tree's game and unit types, with the three-argument unit callback it calls
int sub_000000014038C0C0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x000000014038C0C0
// iblis: differs declared with the unused third callback argument so it fits the unit iterator's callback type

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const long long nBit = (long long)(nQuest * 16) + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}

// Quest 38 status: before the intro, moves to init step 5 (flagging A9 unless A8). Otherwise, unless the player has
// the quest's state 1: with quest 38's state 3, moves to state 2, and with the quest's state 2, to state 1 (flagging
// A7 unless A8), runs sub_000000014038C0C0 on every player and logs state 3 or 2.
// 0x000000014038CE30
void sub_000000014038CE30(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    if (!pQuestData->bNotIntro)
    {
        pQuestData->nInitNo = 5;
        if (!pQuestData->bA8)
            pQuestData->bA9 = 1;
        return;
    }
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
    const int nQuest = pQuestData->nQuest;
    D2_ASSERT(pQuestFlags);
    uint8_t* pBuffer = pQuestFlags->pBuffer;
    if (QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 1))
        return;
    if (QUESTRECORD_GetQuestState(pQuestFlags, 38, 3))
    {
        if (!pQuestData->bA8)
            pQuestData->bA7 = 1;
        pQuestData->nState = 2;
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_000000014038C0C0);
        QUESTS_StateDebug(pQuestData, 3);
    }
    else if (QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 2))
    {
        if (!pQuestData->bA8)
            pQuestData->bA7 = 1;
        pQuestData->nState = 1;
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_000000014038C0C0);
        QUESTS_StateDebug(pQuestData, 2);
    }
}
