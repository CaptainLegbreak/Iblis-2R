#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct D2QuestDataStrc;

struct D2GameStrc
{
    char unk0x00[0x106];
    uint8_t nItemsTxtVersion;               // 0x106
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x10 - 0x08];
    D2UnitStrc* pTarget;                    // 0x10
    D2UnitStrc* pPlayer;                    // 0x18
};

struct D2ItemsTxt
{
    char unk0x00[0x80];
    uint32_t dwCode;                        // 0x80
};

struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};

D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
D2ItemsTxt* sub_000000014025BCE0(unsigned char, int); // 0x14025BCE0

static const int gnQuestStateMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
static const int gnQuestStateClearMasks[8] = { ~1, ~2, ~4, ~8, ~16, ~32, ~64, ~128 };

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnQuestStateMasks[nBit & 7]) != 0;
}

inline void QUESTRECORD_ClearQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    uint8_t* pBuffer = pQuestFlags->pBuffer;
    const int nBit = nQuest * 16 + nState;
    pBuffer[nBit >> 3] &= gnQuestStateClearMasks[nBit & 7];
}

inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    return !pUnit ? -1 : pUnit->dwClassId;
}

// Quest 10 item pickups: picking up item 'vip ', 'box ' or 'msf ' clears quest 10's state 4, 6 or 5 when it is set.
// 0x000000014040AC70
void sub_000000014040AC70(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
    D2ItemsTxt* pItemsTxt = sub_000000014025BCE0(pQuestArg->pGame->nItemsTxtVersion, UNITS_GetClassId(pQuestArg->pTarget));
    if (pItemsTxt->dwCode == ' piv')
    {
        if (QUESTRECORD_GetQuestState(pQuestFlags, 10, 4))
            QUESTRECORD_ClearQuestState(pQuestFlags, 10, 4);
    }
    if (pItemsTxt->dwCode == ' xob')
    {
        if (QUESTRECORD_GetQuestState(pQuestFlags, 10, 6))
            QUESTRECORD_ClearQuestState(pQuestFlags, 10, 6);
    }
    if (pItemsTxt->dwCode == ' fsm')
    {
        if (QUESTRECORD_GetQuestState(pQuestFlags, 10, 5))
            QUESTRECORD_ClearQuestState(pQuestFlags, 10, 5);
    }
}
