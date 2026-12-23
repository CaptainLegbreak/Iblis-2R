#include "D2Assert.h"
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
struct D2GameStrc;
struct D2UnitStrc
{
    int nUnitType;                          // 0x00
    uint32_t dwClassId;                     // 0x04
};
struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};
struct D2QuestDataStrc
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
};
struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x10 - 0x08];
    D2UnitStrc* pTarget;                    // 0x10
    D2UnitStrc* pPlayer;                    // 0x18
    char unk0x20[0x28 - 0x20];
    unsigned long long nMessage;            // 0x28 (read here as a full 8-byte value, not the 16-bit message id)
};
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
struct D2TextHeaderStrc;
void QUESTS_InitScrollTextChain(D2QuestDataStrc* quest, D2TextHeaderStrc* text, unsigned short npcId, int startIndex);   // 0x0000000140365F90

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}

// For item 155 picked up by a player whose quest 0 has no first state set, passes the event on with whether the
// player's class is 3.
// 0x0000000140420420
void sub_0000000140420420(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    if ((uint16_t)(!pQuestArg->pTarget ? -1 : pQuestArg->pTarget->dwClassId) != 155)
        return;
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestData->pGame, pQuestArg->pPlayer);
    D2_ASSERT(pQuestFlags);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 0, 0))
        return;
    QUESTS_InitScrollTextChain(pQuestData, (D2TextHeaderStrc*)pQuestArg->nMessage, 155, pQuestArg->pPlayer && pQuestArg->pPlayer->dwClassId == 3);
}
