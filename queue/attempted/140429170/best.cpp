#include "D2Assert.h"
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};
struct D2GameStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int id;                                 // 0x08
};
struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x18 - 0x08];
    D2UnitStrc* pPlayer;                    // 0x18
    char unk0x20[0x28 - 0x20];
    int nEvent;                             // 0x28
    char unk0x2C[0x30 - 0x2C];
    int nNpcId;                             // 0x30
};
struct D2QuestDataStrc
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x11 - 0x10];
    uint8_t bNotIntro;                      // 0x11
    uint8_t bQuestActive;                   // 0x12
    uint8_t nState;                         // 0x13
    uint8_t nInitNo;                        // 0x14
    char unk0x15[0x1C - 0x15];
    uint8_t nStatusFlags;                   // 0x1C
    char unk0x1D[0x20 - 0x1D];
    int dwPlayerGUIDs[12];                  // 0x20
    uint16_t nGUIDCount;                    // 0x50
    char unk0x52[0x84 - 0x52];
    uint16_t nPendingCount;                 // 0x84
    char unk0x86[0x2F0 - 0x86];
    int nQuest;                             // 0x2F0
};
typedef int(*SUNIT_IterateCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState);   // 0x0000000140367AF0
// iblis: differs takes the quest tree's D2QuestDataStrc, the record its definition calls Quest
void SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, D2UnitStrc* pUnit, SUNIT_IterateCallback pfCallback);   // 0x0000000140378CE0
int sub_0000000140428780(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pData);   // 0x0000000140428780
// iblis: differs declared with the unit iterator's callback type; its third argument is unused
int sub_00000001404287F0(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pData);   // 0x00000001404287F0
// iblis: differs declared with the unit iterator's callback type; its third argument is unused

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}

inline int QUESTS_RemovePlayerGUID(D2QuestDataStrc* pQuestData, int nGUID)
{
    for (int i = 0; i < pQuestData->nGUIDCount; ++i)
    {
        if (pQuestData->dwPlayerGUIDs[i] == nGUID)
        {
            if (i != pQuestData->nGUIDCount - 1)
                pQuestData->dwPlayerGUIDs[i] = pQuestData->dwPlayerGUIDs[pQuestData->nGUIDCount - 1];
            --pQuestData->nGUIDCount;
            return 1;
        }
    }
    return 0;
}

// Quest NPC and player events: talking to NPC 20 or 25 moves the quest on and updates every player; on a player
// event the quest at step 2 logs state 3 if the player's quest is not done, and at step 5 the player leaves the
// quest's list, which closes the quest when no one is left.
// 0x0000000140429170
void sub_0000000140429170(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    if (pQuestData->bNotIntro)
    {
        const int nNpcId = pQuestArg->nNpcId;
        if (nNpcId == 20)
        {
            if (!pQuestData->nInitNo)
            {
                QUESTS_StateDebug(pQuestData, 2);
                pQuestData->nState = 3;
                goto UpdatePlayers;
            }
            if (pQuestData->nInitNo > 3 || pQuestData->nState != 1)
                return;
            pQuestData->nState = 4;
UpdatePlayers:
            pQuestData->nStatusFlags = 0;
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_0000000140428780);
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_00000001404287F0);
            return;
        }
        if (nNpcId == 25)
        {
            if (pQuestData->nInitNo >= 4 || pQuestData->nState == 2)
                return;
            if (pQuestData->nInitNo != 3)
                QUESTS_StateDebug(pQuestData, 3);
            pQuestData->nState = 2;
            goto UpdatePlayers;
        }
    }
    if (pQuestArg->nEvent != 1)
        return;
    if (pQuestData->nInitNo == 2)
    {
        D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
        D2_ASSERT(pQuestFlags);
        if (!QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 0))
            QUESTS_StateDebug(pQuestData, 3);
        return;
    }
    if (pQuestData->nInitNo == 5 && pQuestData->bNotIntro)
    {
        int nGUID = -1;
        if (pQuestArg->pPlayer)
            nGUID = pQuestArg->pPlayer->id;
        if (QUESTS_RemovePlayerGUID(pQuestData, nGUID) && !pQuestData->nGUIDCount && !pQuestData->nPendingCount)
            pQuestData->bQuestActive = 0;
    }
}
