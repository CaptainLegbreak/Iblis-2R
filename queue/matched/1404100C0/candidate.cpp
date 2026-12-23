#include "D2Assert.h"

struct D2UnitStrc;
struct D2QuestDataStrc;
struct Inventory;
struct D2ActiveRoomStrc;
struct D2DynamicPathStrc;
struct D2StaticPathStrc;
struct StatRecord;
struct D2TextHeaderStrc;
struct D2ClientStrc;
struct StatList;
struct D2BitBufferStrc
{
    unsigned char* pBuffer;                 // 0x00
};
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x000
    int bExecuting;                         // 0x008
    int bPickedSet;                         // 0x00C
    D2BitBufferStrc* pQuestFlags;           // 0x010
};
struct D2GameStrc
{
    char p000[0x104];
    unsigned char nDifficulty;              // 0x104
    char p105[0x1];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x20D1];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
struct D2PlayerDataStrc
{
    char p000[0xF0];
    D2ClientStrc* pClient;                  // 0x0F0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char p00C[0x4];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char p018[0x70];
    StatList* stats;                        // 0x088
    char p090[0x48];
    void* pUnkD8;                           // 0x0D8
    char p0E0[0xDD];
    unsigned char tableIndex;               // 0x1BD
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
struct D2Act2Quest6Strc
{
    char p000[0x18];
    int nTyraelsDoorObjectMode;             // 0x018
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
    char p015[0x3];
    int nTargetQuest;                       // 0x018
    unsigned char nStatusFlags;             // 0x01C
    char p01D[0x1CB];
    D2QuestGUIDStrc players;           // 0x1E8
    char p26C[0x4];
    void (*pfCallback[16])(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);// 0x270
    int nQuest;                             // 0x2F0
    int nQuest2;                            // 0x2F4
    char p2F8[0x10];
    void (*pfSeqFilter)(D2QuestDataStrc* pQuestData);// 0x308
    D2QuestDataStrc* pNext;                 // 0x310
};

D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the same objects under the type names this unit uses
int sub_00000001402CA820(D2BitBufferStrc* pQuestFlags, int nQuest, int nState);   // 0x00000001402CA820
void QUESTS_InitScrollTextChain(D2QuestDataStrc* pQuestData, D2TextHeaderStrc* pTextControl, unsigned short nNpcId, int nIndex);   // 0x0000000140365F90
extern const int g_000000014164D1E8[];   // 0x000000014164D1E8

// 0x000000014165ABB0
const unsigned int g_dwBitMasks[32] =
{
    0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80,
    0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
    0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000,
    0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000
};

inline D2Act2Quest6Strc* GetDataEx(D2QuestDataStrc* pQuestData)
{
    return reinterpret_cast<D2Act2Quest6Strc*>(reinterpret_cast<char*>(pQuestData) + 0x20);
}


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

inline int QUESTS_GetGlobalState(D2GameStrc* pGame, int nQuest, int nState)
{
    D2_ASSERT(pGame->pQuestControl->bPickedSet);
    return sub_00000001402CA820(pGame->pQuestControl->pQuestFlags, nQuest, nState);
}

inline bool QUESTS_CheckPlayerGUID(const D2QuestGUIDStrc* pList, int nPlayerGUID)
{
    for (int i = 0; i < pList->nGUIDCount; ++i)
    {
        if (pList->dwPlayerGUIDs[i] == nPlayerGUID)
            return true;
    }
    return false;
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

// ACT2Q6_Callback00_NpcActivate (1.14d, body from Iblis-Codex): picks what an NPC says about the seven tombs.
// 0x00000001404100C0
void sub_00000001404100C0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
    const unsigned short nNpcId = UNITS_GetClassId(pQuestArg->pTarget);
    if (nNpcId == 251)
    {
        if (GetDataEx(pQuestData)->nTyraelsDoorObjectMode == 2)
            QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 251, 2);
        return;
    }
    if (QUESTRECORD_GetQuestState(pQuestFlags, 14, 13))
    {
        if (nNpcId == 176)
        {
            if (!QUESTRECORD_GetQuestState(pQuestFlags, 14, 6))
            {
                QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 176, 6);
                return;
            }
        }
        else if (nNpcId == 175)
        {
            if (!QUESTRECORD_GetQuestState(pQuestFlags, 14, 7))
            {
                QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 175, 6);
                return;
            }
        }
        else if (nNpcId == 177)
        {
            if (!QUESTRECORD_GetQuestState(pQuestFlags, 14, 8))
            {
                QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 177, 6);
                return;
            }
        }
        else if (nNpcId == 202)
        {
            if (!QUESTRECORD_GetQuestState(pQuestFlags, 14, 9))
            {
                QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 202, 6);
                return;
            }
        }
        else if (nNpcId == 244)
        {
            if (!QUESTRECORD_GetQuestState(pQuestFlags, 14, 10))
            {
                QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 244, 6);
                return;
            }
        }
        else if (nNpcId == 178)
        {
            if (!QUESTRECORD_GetQuestState(pQuestFlags, 14, 11))
            {
                QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 178, 6);
                return;
            }
        }
    }
    if (QUESTRECORD_GetQuestState(pQuestFlags, 14, 3))
    {
        QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, 3);
        return;
    }
    if (QUESTRECORD_GetQuestState(pQuestFlags, 14, 4))
    {
        if (nNpcId == 210)
        {
            QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 210, 5);
            return;
        }
        QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, 4);
        return;
    }
    if (QUESTS_CheckGUID(pQuestData, UNITS_GetUnitId(pQuestArg->pPlayer)))
    {
        QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, 4);
        return;
    }
    if (!pQuestData->fState)
        return;
    const int bRewardGranted = QUESTRECORD_GetQuestState(pQuestFlags, 14, 0);
    const int bCustom1 = QUESTRECORD_GetQuestState(pQuestFlags, 14, 13);
    if (bRewardGranted && !bCustom1)
        return;
    if (pQuestData->fState >= 4 && !bCustom1)
        return;
    const int nIndex = g_000000014164D1E8[pQuestData->fState];
    if (nIndex == 1 && nNpcId == 177)
    {
        if (QUESTS_GetGlobalState(pQuestData->pGame, 12, 13) == 1)
            return;
    }
    else if (nIndex == -1 || static_cast<unsigned int>(nIndex) >= 8)
        return;
    QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, nIndex);
}
