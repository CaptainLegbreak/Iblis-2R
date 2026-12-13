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
    char unk0x1D[0x288 - 0x1D];
    void* p288;                             // 0x288
    char unk0x290[0x2F0 - 0x290];
    int nQuest;                             // 0x2F0
};
void sub_000000014036AF00(D2QuestDataStrc* pQuestData, struct D2QuestArgStrc* pQuestArg);   // 0x000000014036AF00
// iblis: differs takes the quest tree's D2QuestDataStrc and D2QuestArgStrc, the records its definition calls Quest and Event
typedef int(*SUNIT_IterateCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState);   // 0x0000000140367AF0
// iblis: differs takes the quest tree's D2QuestDataStrc, the record its definition calls Quest
void SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, D2UnitStrc* pUnit, SUNIT_IterateCallback pfCallback);   // 0x0000000140378CE0
// iblis: differs declared on the quest tree's game and unit types, with the three-argument unit callback it calls
int sub_0000000140421590(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x0000000140421590
// iblis: differs declared with the unused third callback argument so it fits the unit iterator's callback type
int sub_0000000140421610(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x0000000140421610
// iblis: differs declared with the unused third callback argument so it fits the unit iterator's callback type

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}

// On option 17 with the quest past its intro: logs state 3 (clearing the status flags) below init step 3 and moves
// the quest to state 2 (running sub_0000000140421590 on every player) if it is at 1 or below; if either happened,
// runs sub_0000000140421610 on every player. Otherwise on message 1: runs sub_000000014036AF00, then at init step 2,
// unless the player has the quest's first or second state, logs state 3 and runs sub_0000000140421610 on every player.
// 0x0000000140422040
void sub_0000000140422040(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    const int nMessage = pQuestArg->nMessage;
    if (pQuestArg->nOption == 17 && pQuestData->bNotIntro == 1)
    {
        bool bUpdate = false;
        if (pQuestData->nInitNo < 3)
        {
            QUESTS_StateDebug(pQuestData, 3);
            bUpdate = true;
            pQuestData->nStatusFlags = 0;
        }
        if (pQuestData->nState <= 1)
        {
            pQuestData->nState = 2;
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_0000000140421590);
            bUpdate = true;
        }
        if (bUpdate)
        {
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_0000000140421610);
            return;
        }
    }
    if (nMessage != 1)
        return;
    sub_000000014036AF00(pQuestData, pQuestArg);
    if (pQuestData->nInitNo != 2)
        return;
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
    const int nQuest = pQuestData->nQuest;
    D2_ASSERT(pQuestFlags);
    if (QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 0) || QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 1))
        return;
    QUESTS_StateDebug(pQuestData, 3);
    SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_0000000140421610);
}
