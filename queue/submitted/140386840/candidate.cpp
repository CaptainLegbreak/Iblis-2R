#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;

struct D2GameStrc;
struct D2TextHeaderStrc;

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
};

struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x10 - 0x08];
    D2UnitStrc* pTarget;                    // 0x10
    D2UnitStrc* pPlayer;                    // 0x18
    char unk0x20[0x28 - 0x20];
    D2TextHeaderStrc* pTextControl;         // 0x28
};

struct D2QuestDataStrc
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x11 - 0x10];
    bool bNotIntro;                         // 0x11
    char unk0x12[0x14 - 0x12];
    uint8_t nInitNo;                        // 0x14
    char unk0x15[0x2F0 - 0x15];
    int nQuest;                             // 0x2F0
};

D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
void QUESTS_InitScrollTextChain(D2QuestDataStrc* pQuestData, D2TextHeaderStrc* pTextControl, uint16_t nNpcId, int nStartIndex);   // 0x0000000140365F90

static const int gnQuestStateMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };

// 0x000000014165ABB0
const unsigned int g_dwBitMasks[32] =
{
    0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80,
    0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
    0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000,
    0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000
};

inline int BITMANIP_GetBitState(const unsigned char* pBuffer, int nBit)
{
    pBuffer += nBit >> 3;
    return *pBuffer & g_dwBitMasks[nBit & 7];
}

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    return BITMANIP_GetBitState(pQuestFlags->pBuffer, static_cast<long long>(16 * nQuest) + nState) != 0;
}

inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    return !pUnit ? -1 : pUnit->dwClassId;
}

static const int gnTextIndices[] = { -1, 0, 1, 2, 3, 4 };

// NPC text for the quest: index 3 once the player has state 1 (nothing once they also have state 5), otherwise,
// without state 0 and with the quest past its intro (and state 13 from init step 4 on), the index for the quest's init
// step (-1, 0, 1, 2, 3, 4).
// 0x0000000140386840
void sub_0000000140386840(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestData->pGame, pQuestArg->pPlayer);
    const int nQuest = pQuestData->nQuest;
    const int bState0 = QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 0);
    const int bState13 = QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 13);
    const int nNpcId = UNITS_GetClassId(pQuestArg->pTarget);

    int nIndex;
    if (QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 1))
    {
        if (QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 5))
            return;
        nIndex = 3;
    }
    else
    {
        if (bState0)
            return;
        if (pQuestData->nInitNo >= 4 && !bState13)
            return;
        if (!pQuestData->bNotIntro)
            return;
        nIndex = gnTextIndices[pQuestData->nInitNo];
        if (nIndex == -1 || (unsigned int)nIndex >= 8)
            return;
    }
    QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, nIndex);
}
