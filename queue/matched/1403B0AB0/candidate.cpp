#include "D2Assert.h"

struct D2UnitStrc;
struct D2QuestDataStrc;
struct D2TextHeaderStrc;
struct D2BitBufferStrc
{
    unsigned char* pBuffer;                 // 0x00
};
struct D2GameStrc
{
    char p000[0x104];
    unsigned char nSlot;                    // 0x104
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
};
struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x000
    char p008[0x8];
    D2UnitStrc* pTarget;                    // 0x010
    D2UnitStrc* pPlayer;                    // 0x018
    char p020[0x8];
    D2TextHeaderStrc* pTextControl;         // 0x028
};
struct D2QuestGUIDStrc
{
    int dwPlayerGUIDs[32];                  // 0x00
    unsigned short nGUIDCount;              // 0x80
};
struct D2QuestDataStrc
{
    int id;                                 // 0x000
    char p004[0x4];
    D2GameStrc* pGame;                      // 0x008
    char p010[0x1];
    bool bNotIntro;                         // 0x011
    char p012[0x2];
    unsigned char fState;                   // 0x014
    char p015[0x1D3];
    D2QuestGUIDStrc players;                // 0x1E8
    char p26C[0x84];
    int nQuest;                             // 0x2F0
};

D2BitBufferStrc* sub_00000001402C4E80(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001402C4E80
// iblis: differs the same objects under the type names this unit uses
void QUESTS_InitScrollTextChain(D2QuestDataStrc* pQuestData, D2TextHeaderStrc* pTextControl, unsigned short nNpcId, int nIndex);   // 0x000000014031AB20
extern const int g_0000000141573788[];   // 0x0000000141573788


// 0x0000000141578EC0
const unsigned int g_dwBitMasks[32] =
{
    0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80,
    0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
    0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000,
    0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000
};

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    const int nBit = 16 * nQuest + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & g_dwBitMasks[nBit & 7]) != 0;
}

inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}

inline unsigned int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

inline bool QUESTS_CheckGUID(D2QuestDataStrc* pQuestData, int nPlayerGUID)
{
    for (int i = 0; i < pQuestData->players.nGUIDCount; ++i)
    {
        if (pQuestData->players.dwPlayerGUIDs[i] == nPlayerGUID)
            return true;
    }
    return false;
}

// Quest 9, NPC text: 3 for a rewarded player, 4 for one in the quest's list, or the text of the quest's state.
// 0x00000001403B0AB0
void sub_00000001403B0AB0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    const unsigned short nNpcId = UNITS_GetClassId(pQuestArg->pTarget);
    D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pQuestArg->pGame, pQuestArg->pPlayer);
    const int bCustom1 = QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 13);
    const int bRewardGranted = QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 0);
    if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 1))
    {
        QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, 3);
        return;
    }
    if (QUESTS_CheckGUID(pQuestData, UNITS_GetUnitId(pQuestArg->pPlayer)))
    {
        QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, 4);
        return;
    }
    if (bRewardGranted == 1)
        return;
    if (!pQuestData->fState)
        return;
    if (pQuestData->fState >= 4 && !bCustom1)
        return;
    const int nIndex = g_0000000141573788[pQuestData->fState];
    if (nIndex != -1 && static_cast<unsigned int>(nIndex) < 9)
        QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, nIndex);
}
