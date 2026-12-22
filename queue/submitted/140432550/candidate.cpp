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
    char unk0x1D[0x33 - 0x1D];
    bool b33;                               // 0x33
    char unk0x34[0x288 - 0x34];
    void* p288;                             // 0x288
    char unk0x290[0x2F0 - 0x290];
    int nQuest;                             // 0x2F0
};
typedef int(*SUNIT_IterateCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState);   // 0x0000000140367AF0
// iblis: differs takes the quest tree's D2QuestDataStrc, the record its definition calls Quest
void SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, D2UnitStrc* pUnit, SUNIT_IterateCallback pfCallback);   // 0x0000000140378CE0
// iblis: differs declared on the quest tree's game and unit types, with the three-argument unit callback it calls
int sub_0000000140431820(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x0000000140431820
// iblis: differs declared with the unused third callback argument so it fits the unit iterator's callback type
int sub_0000000140431F20(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x0000000140431F20
// iblis: differs declared with the unused third callback argument so it fits the unit iterator's callback type

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}

struct D2UnitCountStrc
{
    int nLevelId;                           // 0x00
    int nUnits;                             // 0x04
};
void sub_0000000140310270(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitCountStrc* pCount);   // 0x0000000140310270
// iblis: differs the count record is the tree's Count, named here for what it holds
void sub_0000000140378EF0(D2GameStrc* pGame, void (*pfCallback)(D2GameStrc*, D2UnitStrc*, D2UnitCountStrc*), D2UnitCountStrc* pCount);   // 0x0000000140378EF0
// iblis: differs this unit declares it on its own view of the same types
void sub_000000014036AF00(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014036AF00
// iblis: differs takes the quest tree's D2QuestDataStrc and D2QuestArgStrc, the records its definition calls Quest and Event

// On message 103: runs sub_000000014036AF00, then at init step 2, unless the player has the quest's state 0, logs
// state 3, runs sub_0000000140431820 on every player and moves the quest to state 1 if it was at 0. On message 105,
// once the quest is at state 4 or later and the flag at +0x33 is clear: when no counted unit is in level 105, runs
// sub_0000000140431F20 on every player and sets that flag.
// 0x0000000140432550
void sub_0000000140432550(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{ D2QuestDataStrc* l_pQuestData = pQuestData;
    const int nMessage = pQuestArg->nMessage;
    if (nMessage == 103)
    {
        sub_000000014036AF00(l_pQuestData, pQuestArg);
        if (l_pQuestData->nInitNo != 2)
            return;
        const int nQuest = l_pQuestData->nQuest;
        D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
        D2_ASSERT(pQuestFlags);
        if (QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 0))
            return;
        QUESTS_StateDebug(l_pQuestData, 3);
        SUNIT_IterateUnitsOfType(l_pQuestData->pGame, 0, nullptr, sub_0000000140431820);
        if (!l_pQuestData->nState)
        {
            l_pQuestData->nStatusFlags = 0;
            l_pQuestData->nState = 1;
        }
        return;
    }
    if (nMessage != 105 || l_pQuestData->nState < 4 || l_pQuestData->b33)
        return;
    D2UnitCountStrc tCount = {};
     
    tCount.nLevelId = nMessage;
    sub_0000000140378EF0(pQuestArg->pGame, sub_0000000140310270, &tCount);
    if (tCount.nUnits)
        return;
    SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, nullptr, sub_0000000140431F20);
    l_pQuestData->b33 = true;
}
