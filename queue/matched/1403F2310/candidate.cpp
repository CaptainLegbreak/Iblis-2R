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

struct D2QuestGUIDStrc
{
    int dwPlayerGUIDs[32];                  // 0x00
    unsigned short nGUIDCount;              // 0x80
};

struct D2QuestDataStrc
{
    char unk0x00[0x11];
    bool bNotIntro;                         // 0x11
    char unk0x12[0x14 - 0x12];
    uint8_t nInitNo;                        // 0x14
    char unk0x15[0x2C - 0x15];
    bool b2C;                               // 0x2C
    char unk0x2D[0x1E8 - 0x2D];
    D2QuestGUIDStrc players;           // 0x1E8
    char unk0x26C[0x2F0 - 0x26C];
    int nQuest;                             // 0x2F0
};

D2BitBufferStrc* sub_00000001402C4E80(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001402C4E80
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
void QUESTS_InitScrollTextChain(D2QuestDataStrc* pQuestData, D2TextHeaderStrc* pTextControl, uint16_t nNpcId, int nStartIndex);   // 0x000000014031AB20


// 0x0000000141578EC0
const unsigned int g_dwBitMasks[32] =
{
    0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80,
    0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
    0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000,
    0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000
};

static const int gnTextIndices[] = { -1, 0, 1, 2, 3, 4, 5, 6 };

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

inline unsigned int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwUnitId;
}

inline bool QUESTS_CheckPlayerGUID(const D2QuestDataStrc* pQuest, int nGUID)
{
    for (int i = 0; i < pQuest->players.nGUIDCount; ++i)
    {
        if (pQuest->players.dwPlayerGUIDs[i] == nGUID)
            return true;
    }
    return false;
}



// Quest 21 text: index 5 at the quest's state 4 (unless flagged at 0x2C); once quest 21 is done, only for a player in
// the quest's GUID list. Then index 6 from init step 6 on with state 13, or the step's index after the intro.
// 0x00000001403F2310
void sub_00000001403F2310(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pQuestArg->pGame, pQuestArg->pPlayer);
    const int bDone = QUESTRECORD_GetQuestState(pQuestFlags, 21, 0);
    const int bState13 = QUESTRECORD_GetQuestState(pQuestFlags, 21, 13);
    const int nNpcId = UNITS_GetClassId(pQuestArg->pTarget);

    if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 4))
    {
        if (pQuestData->b2C)
            return;
        QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, 5);
        return;
    }
    else
    {
        if (bDone && !QUESTS_CheckPlayerGUID(pQuestData, UNITS_GetUnitId(pQuestArg->pPlayer)))
            return;
        if (pQuestData->nInitNo >= 6)
        {
            if (!bState13)
                return;
            QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, 6);
            return;
        }
        else
        {
            if (!pQuestData->bNotIntro)
                return;
            const int nIndex = gnTextIndices[pQuestData->nInitNo];
            if (nIndex == -1 || (unsigned int)nIndex >= 8)
                return;
            QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, nIndex);
        }
    }
}
