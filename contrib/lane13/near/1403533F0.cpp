#include "D2Assert.h"
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
struct D2GameStrc;
struct D2UnitStrc;
struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};
#pragma pack(push, 1)
struct D2QuestStatePacketStrc
{
    uint8_t nHeader;                        // 0x00
    uint16_t nQuest;                        // 0x01
};
#pragma pack(pop)
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer

static const int gnQuestStateMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
__forceinline int BITMANIP_GetBitState(unsigned char* p, long long bit) { return p[bit >> 3] & gnQuestStateMasks[bit & 7]; }
__forceinline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    
    return BITMANIP_GetBitState(pQuestFlags->pBuffer, 16 * nQuest + nState) != 0;
}

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const long long nBit = (long long)(nQuest * 16) + nState;
    pQuestFlags->pBuffer[nBit >> 3] |= gnQuestStateMasks[nBit & 7];
}

__forceinline int QUESTS_GetPlayerQuestState(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nQuest, int nState)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pGame, pPlayer);
    D2_ASSERT(pQuestFlags);
    return QUESTRECORD_GetQuestState(pQuestFlags, nQuest, nState);
}

__forceinline void QUESTS_SetPlayerQuestState(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nQuest, int nState)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pGame, pPlayer);
    D2_ASSERT(pQuestFlags);
    QUESTRECORD_SetQuestState(pQuestFlags, nQuest, nState);
}

// Client quest packet (3 bytes): for a quest below 42 that the player has finished and not yet marked, sets its
// state 12 and returns 0; returns 1 otherwise.
// 0x00000001403533F0
int sub_00000001403533F0(D2GameStrc* pGame, D2UnitStrc* pPlayer, uint8_t* pData, int nSize)
{
    D2_ASSERT(nSize == 3);
    D2QuestStatePacketStrc tPacket = *(D2QuestStatePacketStrc*)pData;
    if (tPacket.nQuest >= 42)
        return 1;
    if (QUESTS_GetPlayerQuestState(pGame, pPlayer, tPacket.nQuest, 12))
        return 1;
    if (!QUESTS_GetPlayerQuestState(pGame, pPlayer, tPacket.nQuest, 0))
        return 1;
    QUESTS_SetPlayerQuestState(pGame, pPlayer, tPacket.nQuest, 12);
    return 0;
}
