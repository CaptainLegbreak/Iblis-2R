#include "D2Assert.h"
struct D2BitBufferStrc
{
    unsigned char* pBuffer;
};
struct D2GameStrc
{
    char unk0x00[0x104];
    unsigned char nSlot;                    // 0x104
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
    int dwUnitId;                           // 0x08
    char unk0x0C[0x10 - 0x0C];
    D2PlayerDataStrc* pPlayerData;          // 0x10
};
struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x10 - 0x08];
    D2UnitStrc* pTarget;                    // 0x10
    D2UnitStrc* pPlayer;                    // 0x18
};
struct D2QuestDataStrc
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x13 - 0x10];
    unsigned char nState;                         // 0x13
    unsigned char nInitNo;                        // 0x14
    char unk0x15[0xB8 - 0x15];
    bool bB8;                               // 0xB8
    char unk0xB9[0x2F0 - 0xB9];
    int nQuest;                             // 0x2F0
};
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
void sub_00000001403333B0(D2ClientStrc* pClient, int nValue, int nSlot);   // 0x00000001403333B0

// Returns the client of a player unit, or null for anything else.
inline D2ClientStrc* GetPlayerClient(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}

// QUESTRECORD_GetQuestState and QUESTRECORD_SetQuestState, inlined across files by LTCG.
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

// Quest status: once the quest is done or has state 15, sets state 10 and calls 0x1403333B0 with 5 for the player's
// client. Otherwise, unless state 1 is set, with state 3 (or state 2, which also flags B8) it moves to state 1 and
// init step 3.
// 0x0000000140390FD0
void sub_0000000140390FD0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
    const int nQuest = pQuestData->nQuest;
    D2_ASSERT(pQuestFlags);
    if (QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 0) || QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 15))
    {
        QUESTRECORD_SetQuestState(pQuestFlags, nQuest, 10);
        int nSlot = pQuestData->pGame->nSlot;
        D2ClientStrc* pClient = GetPlayerClient(pQuestArg->pPlayer);
        sub_00000001403333B0(pClient, 5, nSlot);
        return;
    }
    if (QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 1))
        return;
    if (!QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 3))
    {
        if (!QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 2))
            return;
        pQuestData->bB8 = 1;
    }
    pQuestData->nState = 1;
    pQuestData->nInitNo = 3;
}
