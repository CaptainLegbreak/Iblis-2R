#include "D2Assert.h"

struct D2QuestDataStrc;
struct D2TextHeaderStrc;
struct D2BitBufferStrc
{
    unsigned char* pBuffer;                 // 0x00
};
struct D2GameStrc;
struct D2UnitStrc;
struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x000
    char p008[0x8];
    D2UnitStrc* pTarget;                    // 0x010
    D2UnitStrc* pPlayer;                    // 0x018
    char p020[0x8];
    D2TextHeaderStrc* pTextControl;         // 0x028
    unsigned short nMessageIndex;           // 0x030
};
struct D2QuestDataStrc
{
    int id;                                 // 0x000
    char p004[0x4];
    D2GameStrc* pGame;                      // 0x008
    char p010[0x4];
    unsigned char fState;                   // 0x014
    char p015[0x2DB];
    int nQuest;                             // 0x2F0
    char p2F4[0x1C];
    D2QuestDataStrc* next;                 // 0x310
};

D2BitBufferStrc* sub_00000001402C4E80(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001402C4E80
// iblis: differs the same objects under the type names this unit uses
// 0x0000000141578EC0
const unsigned int g_dwBitMasks[32] =
{
    0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80,
    0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
    0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000,
    0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000
};

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    unsigned char* pBuffer = pQuestFlags->pBuffer;
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    pBuffer[nBit >> 3] |= g_dwBitMasks[nBit & 7];
}

// ACT5Q6_Callback11_ScrollMessage (1.14d, body from Iblis-Codex): remembers which NPC has told the player about Baal.
// 0x0000000140344AE0
void ACT5Q6_Callback11_ScrollMessage(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    switch (pQuestArg->nMessageIndex)
    {
    case 20178:
        QUESTRECORD_SetQuestState(sub_00000001402C4E80(pQuestData->pGame, pQuestArg->pPlayer), pQuestData->nQuest, 4);
        break;
    case 20177:
        QUESTRECORD_SetQuestState(sub_00000001402C4E80(pQuestData->pGame, pQuestArg->pPlayer), pQuestData->nQuest, 5);
        break;
    case 20179:
        QUESTRECORD_SetQuestState(sub_00000001402C4E80(pQuestData->pGame, pQuestArg->pPlayer), pQuestData->nQuest, 6);
        break;
    case 20175:
        QUESTRECORD_SetQuestState(sub_00000001402C4E80(pQuestData->pGame, pQuestArg->pPlayer), pQuestData->nQuest, 7);
        break;
    case 20180:
        QUESTRECORD_SetQuestState(sub_00000001402C4E80(pQuestData->pGame, pQuestArg->pPlayer), pQuestData->nQuest, 8);
        break;
    case 20176:
        QUESTRECORD_SetQuestState(sub_00000001402C4E80(pQuestData->pGame, pQuestArg->pPlayer), pQuestData->nQuest, 9);
        break;
    }
}
