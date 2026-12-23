// iblis: std:c++17
#include "D2Assert.h"
typedef unsigned char uint8_t;
struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};
struct D2ClientStrc;
struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int id;                                 // 0x08
    char unk0x0C[0x10 - 0x0C];
    D2PlayerDataStrc* pPlayerData;          // 0x10
};
struct D2GameStrc;
struct D2QuestDataStrc
{
    int id;                                 // 0x00
    char unk0x04[0x08 - 0x04];
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x11 - 0x10];
    bool bNotIntro;                         // 0x11
    char unk0x12[0x13 - 0x12];
    uint8_t nState;                         // 0x13
    uint8_t nInitNo;                        // 0x14
    char unk0x15[0x1C - 0x15];
    uint8_t nStatusFlags;                   // 0x1C
    char unk0x1D[0x20 - 0x1D];
    char pQuestTail[0x38 - 0x20];           // 0x20
    int n38;                                // 0x38
    int n3C;                                // 0x3C
    char unk0x40[0x44 - 0x40];
    int n44;                                // 0x44
    char unk0x48[0x4A - 0x48];
    bool b4A;                               // 0x4A
    char unk0x4B[0x4C - 0x4B];
    int nLastGUID;                          // 0x4C
    char unk0x50[0x310 - 0x50];
    D2QuestDataStrc* next;                  // 0x310
};
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x00
};
struct D2GameStrc
{
    char unk0x00[0x21D8];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
typedef int(*SUNIT_IterateCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
struct Target_14035EB80;
struct PayloadRef;
void sub_000000014035E2F0(Target_14035EB80* pClient, void* pUnused, unsigned char nType, unsigned int nArg, PayloadRef* pQuestFlags);   // 0x000000014035E2F0
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState);   // 0x0000000140367AF0
// iblis: differs takes the quest tree's D2QuestDataStrc, the record its definition calls Quest
void SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, D2UnitStrc* pUnit, SUNIT_IterateCallback pfCallback);   // 0x0000000140378CE0
// iblis: differs declared on the quest tree's game and unit types, with the three-argument unit callback it calls
int sub_000000014040D5D0(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pData);   // 0x000000014040D5D0
// iblis: differs declared with the unit iterator's callback type; its third argument is unused
struct QuestState_14040D7B0;
void sub_000000014040D7B0(D2QuestDataStrc* pQuestData, QuestState_14040D7B0* pQuestTail);   // 0x000000014040D7B0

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

inline D2ClientStrc* GetClient(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}

// Records a player's turn-in on quest 9 (counters and last GUID), resends the player's quest flags, sets quest 10
// state 11, then advances quest 11: past the intro it logs state 1 at init step 0 and moves state 0 to 1 for every
// player; before the intro it runs its intro step.
// 0x000000014040A600
void sub_000000014040A600(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 9);
    if (pQuestData)
    {
        pQuestData->b4A = true;
        int nGUID = -1;
        if (pPlayer)
            nGUID = pPlayer->id;
        --pQuestData->n38;
        --pQuestData->n44;
        ++pQuestData->n3C;
        pQuestData->nLastGUID = nGUID;
    }
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pGame, pPlayer);
    sub_000000014035E2F0(reinterpret_cast<Target_14035EB80*>(GetClient(pPlayer)), nullptr, 6, 0, reinterpret_cast<PayloadRef*>(sub_000000014030DF30(pGame, pPlayer)));
    D2_ASSERT(pQuestFlags);
    QUESTRECORD_SetQuestState(pQuestFlags, 10, 11);
    pQuestData = QUESTS_GetQuestData(pGame, 11);
    if (!pQuestData)
        return;
    QuestState_14040D7B0* pQuestTail = reinterpret_cast<QuestState_14040D7B0*>(pQuestData->pQuestTail);
    if (pQuestData->bNotIntro)
    {
        if (!pQuestData->nInitNo)
            QUESTS_StateDebug(pQuestData, 1);
        if (!pQuestData->nState)
        {
            pQuestData->nStatusFlags = 0;
            pQuestData->nState = 1;
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_000000014040D5D0);
        }
    }
    else
    {
        sub_000000014040D7B0(pQuestData, pQuestTail);
    }
}
