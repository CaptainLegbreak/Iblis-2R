#include "D2Assert.h"

struct D2QuestDataStrc;
struct D2TextHeaderStrc;
struct D2BitBufferStrc
{
    unsigned char* pBuffer;                 // 0x00
};
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x000
};
struct D2GameStrc
{
    char p000[0x21D8];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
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
struct D2Act5Quest5Strc
{
    char p000[0x44];
    int nAncientsAlive;                     // 0x044
    bool bAncientsActivated;                // 0x048
};
struct D2Act5Quest6Strc
{
    char p000[0x98];
    bool bQuestStarted;                     // 0x098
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
void QUESTS_InitScrollTextChain(D2QuestDataStrc* pQuestData, D2TextHeaderStrc* pTextControl, unsigned short nNpcId, int nIndex);   // 0x000000014031AB20

extern const int gnA5Q6NpcActivateIndices[4];   // 0x0000000141572670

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

inline unsigned int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId)
{
    if (!pGame->pQuestControl)
        return nullptr;
    for (D2QuestDataStrc* pQuest = pGame->pQuestControl->pLastQuest; pQuest; pQuest = pQuest->next)
    {
        if (pQuest->id == nQuestId)
            return pQuest;
    }
    return nullptr;
}

template <typename T>
inline T* GetDataEx(D2QuestDataStrc* pQuestData)
{
    return reinterpret_cast<T*>(reinterpret_cast<char*>(pQuestData) + 0x20);
}

// ACT5Q6_Callback00_NpcActivate (1.14d, body from Iblis-Codex): picks what an NPC says about Baal.
// 0x0000000140344D40
void ACT5Q6_Callback00_NpcActivate(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pQuestData->pGame, pQuestArg->pPlayer);
    const short nNpcId = UNITS_GetClassId(pQuestArg->pTarget);
    D2Act5Quest6Strc* pQuestDataEx = GetDataEx<D2Act5Quest6Strc>(pQuestData);
    if (nNpcId >= 537 && nNpcId <= 539)
    {
        D2QuestDataStrc* pAncientsQuest = QUESTS_GetQuestData(pQuestData->pGame, 35);
        if (pAncientsQuest && GetDataEx<D2Act5Quest5Strc>(pAncientsQuest)->bAncientsActivated
            && !GetDataEx<D2Act5Quest5Strc>(pAncientsQuest)->nAncientsAlive)
        {
            if ((pQuestData->fState == 1 && !pQuestDataEx->bQuestStarted) || (pQuestData->fState == 2 && pQuestDataEx->bQuestStarted))
                QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, 3);
        }
        return;
    }

    if (QUESTRECORD_GetQuestState(pQuestFlags, 40, 0))
    {
        switch (nNpcId)
        {
        case 511:
            if (!QUESTRECORD_GetQuestState(pQuestFlags, 40, 4))
                QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, 2);
            else if (QUESTRECORD_GetQuestState(pQuestFlags, 40, 13))
                QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, 3);
            break;
        case 520:
            if (!QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 10))
            {
                if (!QUESTRECORD_GetQuestState(pQuestFlags, 40, 5))
                    QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, 4);
                else if (QUESTRECORD_GetQuestState(pQuestFlags, 40, 13))
                    QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, 5);
            }
            break;
        case 513:
            if (!QUESTRECORD_GetQuestState(pQuestFlags, 40, 6))
                QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, 2);
            else if (QUESTRECORD_GetQuestState(pQuestFlags, 40, 13))
                QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, 3);
            break;
        case 521:
            if (QUESTRECORD_GetQuestState(pQuestFlags, 40, 13))
                QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, 2);
            break;
        case 515:
            if (!QUESTRECORD_GetQuestState(pQuestFlags, 40, 8))
                QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, 2);
            else if (QUESTRECORD_GetQuestState(pQuestFlags, 40, 13))
                QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, 3);
            break;
        case 512:
            if (!QUESTRECORD_GetQuestState(pQuestFlags, 40, 9))
                QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, 2);
            else if (QUESTRECORD_GetQuestState(pQuestFlags, 40, 13))
                QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, 3);
            break;
        }
        return;
    }

    if (pQuestData->fState < 4)
    {
        const int nIndex = gnA5Q6NpcActivateIndices[pQuestData->fState];
        if (nIndex != -1 && static_cast<unsigned int>(nIndex) < 9)
            QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, nIndex);
    }
}
