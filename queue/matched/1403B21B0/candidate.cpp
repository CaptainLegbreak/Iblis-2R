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
bool ACT2Q2_CheckItemsAndState(D2QuestDataStrc* pQuestData, D2UnitStrc* pPlayer, unsigned char* pIndex);   // 0x00000001403B1920
// iblis: differs the same objects under the type names this unit uses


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
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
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

// Quest 10, text of the NPC 244: 4 for a rewarded player, the index of the player's items, 5 for a player in the
// quest's list, or that index with the ones above 9 turned into 6.
// 0x00000001403B21B0
void ACT2Q2_Callback00_NpcActivate(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2QuestDataStrc* pQuest = pQuestData;
    D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pQuestArg->pGame, pQuestArg->pPlayer);
    const int bCustom1 = QUESTRECORD_GetQuestState(pQuestFlags, 10, 13);
    const int bRewardGranted = QUESTRECORD_GetQuestState(pQuestFlags, 10, 0);
    const unsigned short nNpcId = UNITS_GetClassId(pQuestArg->pTarget);
    if (nNpcId != 244)
        return;
    if (QUESTRECORD_GetQuestState(pQuestFlags, 10, 1))
    {
        QUESTS_InitScrollTextChain(pQuest, pQuestArg->pTextControl, nNpcId, 4);
        return;
    }
    unsigned char nText;
    const bool bText = ACT2Q2_CheckItemsAndState(pQuest, pQuestArg->pPlayer, &nText);
    unsigned char nIndex = nText;
    if (bText && nIndex != 255)
    {
        QUESTS_InitScrollTextChain(pQuest, pQuestArg->pTextControl, 244, nIndex);
        return;
    }
    if (QUESTS_CheckGUID(pQuest, UNITS_GetUnitId(pQuestArg->pPlayer)))
    {
        QUESTS_InitScrollTextChain(pQuest, pQuestArg->pTextControl, nNpcId, 5);
        return;
    }
    if (bRewardGranted == 1 && !bCustom1)
        return;
    if (bRewardGranted == 1 && bCustom1 == 1)
        return;
    if (nIndex > 9 && QUESTRECORD_GetQuestState(pQuestFlags, 10, 3))
        nIndex = 6;
    if (nIndex <= 9)
        QUESTS_InitScrollTextChain(pQuest, pQuestArg->pTextControl, 244, nIndex);
}
