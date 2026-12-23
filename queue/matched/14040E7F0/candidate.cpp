#include "D2Assert.h"
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};
struct D2QuestInfoStrc
{
    void* pLastQuest;                       // 0x00
    int bExecuting;                         // 0x08
    int bPickedSet;                         // 0x0C
    D2BitBufferStrc* pQuestFlags;           // 0x10
};
struct D2GameStrc
{
    char unk0x00[0x104];
    uint8_t nSlot;                          // 0x104
    char unk0x105[0x21D8 - 0x105];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
struct D2UnitStrc;
struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x18 - 0x08];
    D2UnitStrc* pPlayer;                    // 0x18
};
struct D2QuestDataStrc
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x13 - 0x10];
    uint8_t nState;                         // 0x13
    uint8_t nInitNo;                        // 0x14
    char unk0x15[0x32 - 0x15];
    bool bShowActive;                           // 0x32
    char unk0x33[0x64 - 0x33];
    uint16_t nActiveState;                  // 0x64
};
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
void* GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014027D6D0
// iblis: differs declared on the quest tree's unit type
struct Unit;
struct Inventory;
Unit*ITEMS_FindQuestItemInInventory(Inventory*pInventory,unsigned code,unsigned char diff);   // 0x000000014032D450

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

inline void* QUESTS_FindPlayerItem(D2UnitStrc* pUnit, int dwCode, unsigned char nSlot)
{
    void* pInventory = GetPlayerData(pUnit);
    return ((void*)ITEMS_FindQuestItemInInventory((Inventory*)pInventory, dwCode, nSlot));
}

// Quest 12 player join: a finished quest 11 or quest 10 activates the quest. A finished quest 12 (or one at state
// 1) also sets state 13 on the game's quest record. Otherwise the quest starts at step 1 when the player holds the
// 'hst' item and moves to the step its highest state 2 to 5 calls for.
// 0x000000014040E7F0
void sub_000000014040E7F0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
    D2_ASSERT(pQuestFlags);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 11, 0))
    {
        pQuestData->bShowActive = true;
        pQuestData->nActiveState = 2;
    }
    if (QUESTRECORD_GetQuestState(pQuestFlags, 12, 0) || QUESTRECORD_GetQuestState(pQuestFlags, 12, 1))
    {
        D2QuestInfoStrc* pQuestControl = pQuestData->pGame->pQuestControl;
        D2_ASSERT(pQuestControl->bPickedSet);
        D2_ASSERT(pQuestControl->pQuestFlags);
        QUESTRECORD_SetQuestState(pQuestControl->pQuestFlags, 12, 13);
        pQuestData->bShowActive = true;
        pQuestData->nActiveState = 2;
        return;
    }
    if (QUESTS_FindPlayerItem(pQuestArg->pPlayer, ' tsh', pQuestArg->pGame->nSlot))
    {
        pQuestData->nState = 1;
        pQuestData->nInitNo = 1;
    }
    if (QUESTRECORD_GetQuestState(pQuestFlags, 12, 5))
    {
        pQuestData->nState = 4;
        pQuestData->nInitNo = 4;
        pQuestData->bShowActive = true;
        pQuestData->nActiveState = 2;
    }
    else if (QUESTRECORD_GetQuestState(pQuestFlags, 12, 4))
    {
        pQuestData->nState = 3;
        pQuestData->nInitNo = 4;
        pQuestData->bShowActive = true;
        pQuestData->nActiveState = 2;
    }
    else if (QUESTRECORD_GetQuestState(pQuestFlags, 12, 3))
    {
        pQuestData->nState = 3;
        pQuestData->nInitNo = 3;
        pQuestData->bShowActive = true;
        pQuestData->nActiveState = 2;
    }
    else if (QUESTRECORD_GetQuestState(pQuestFlags, 12, 2))
    {
        pQuestData->nState = 2;
        pQuestData->nInitNo = 2;
        pQuestData->bShowActive = true;
        pQuestData->nActiveState = 2;
    }
    if (QUESTRECORD_GetQuestState(pQuestFlags, 10, 0))
    {
        pQuestData->bShowActive = true;
        pQuestData->nActiveState = 2;
    }
}
