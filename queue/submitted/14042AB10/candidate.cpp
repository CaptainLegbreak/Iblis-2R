// 0x000000014042AB10  quest 6: marks states 13 and 1 and notifies the player's client
#include "D2Assert.h"
struct D2BitBufferStrc
{
    unsigned char* pBuffer;
};
struct D2GameStrc
{
    char unk0x00[0x104];
    unsigned char nSlot;                    // 0x104
    char unk0x105;
    unsigned char nItemsTxtVersion;         // 0x106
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
    char unk0x04[0x10 - 0x04];
    D2PlayerDataStrc* pPlayerData;          // 0x10
};
void sub_00000001403333B0(D2ClientStrc* pClient, int nValue, int nSlot);   // 0x00000001403333B0

// Returns the client of a player unit, or null for anything else.
inline D2ClientStrc* GetPlayerClient(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}

// QUESTRECORD_SetQuestState, inlined across files by LTCG.
inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    pQuestFlags->pBuffer[nBit >> 3] |= gnMasks[nBit & 7];
}

// Quest 6: sets states 13 and 1 and calls 0x1403333B0 for the player's client with 1.
// 0x000000014042AB10
void sub_000000014042AB10(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2BitBufferStrc* pQuestFlags)
{
    D2_ASSERT(pQuestFlags);
    QUESTRECORD_SetQuestState(pQuestFlags, 6, 13);
    QUESTRECORD_SetQuestState(pQuestFlags, 6, 1);
    int nSlot = pGame->nSlot;
    sub_00000001403333B0(GetPlayerClient(pPlayer), 1, nSlot);
}
