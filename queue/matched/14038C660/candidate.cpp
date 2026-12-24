#include "D2Assert.h"

struct D2BitBufferStrc
{
    unsigned char* pBuffer;                 // 0x00
};
struct D2GameStrc;
struct D2TextHeaderStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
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
    int id;                                 // 0x000
    char unk0x04[0x08 - 0x04];
    D2GameStrc* pGame;                      // 0x008
    char unk0x10[0x11 - 0x10];
    bool bNotIntro;                          // 0x011
    char unk0x12[0x14 - 0x12];
    unsigned char nInitNo;                  // 0x014
    char unk0x15[0x1E8 - 0x15];
    D2QuestGUIDStrc players;           // 0x1E8
    char unk0x26C[0x2F0 - 0x26C];
    int nQuest;                       // 0x2F0
};
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
void QUESTS_InitScrollTextChain(D2QuestDataStrc* quest, D2TextHeaderStrc* text, unsigned short npcId, int startIndex);   // 0x0000000140365F90
extern const int g_000000014164C508[];   // 0x000000014164C508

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
    const unsigned int nMask = g_dwBitMasks[nBit & 7];
    nBit >>= 3;
    return pBuffer[nBit] & nMask;
}

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    return BITMANIP_GetBitState(pQuestFlags->pBuffer, static_cast<long long>(16 * nQuest) + nState) != 0;
}
inline bool QUESTS_IsPlayerInList(const D2QuestDataStrc* pQuestData, int nUnitId)
{
    for (int i = 0; i < pQuestData->players.nGUIDCount; ++i)
    {
        if (pQuestData->players.dwPlayerGUIDs[i] == nUnitId)
            return true;
    }
    return false;
}

inline unsigned int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    unsigned int nClassId = -1;
    if (pUnit)
        nClassId = pUnit->dwClassId;
    return nClassId;
}

inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    unsigned int nUnitId = -1;
    if (pUnit)
        nUnitId = pUnit->dwUnitId;
    return nUnitId;
}

// What an NPC has to say about the quest to a player whose record of quest 37 is done.
// 0x000000014038C660
void sub_000000014038C660(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestData->pGame, pQuestArg->pPlayer);
    const int nQuest = pQuestData->nQuest;
    const int bDone = QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 0);
    const int bSeen = QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 13);
    const int nNpcId = UNITS_GetClassId(pQuestArg->pTarget);
    if (!QUESTRECORD_GetQuestState(pQuestFlags, 37, 0) && !QUESTRECORD_GetQuestState(pQuestFlags, 37, 1))
        return;
    if ((unsigned short)nNpcId == 0x200 && pQuestData->nInitNo == 1)
    {
        if (!QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 1) && !bDone)
            QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 0x200, 0);
        return;
    }
    if (QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 1))
    {
        QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, QUESTRECORD_GetQuestState(pQuestFlags, 38, 4) ? 4 : 3);
        return;
    }
    if (QUESTS_IsPlayerInList(pQuestData, UNITS_GetUnitId(pQuestArg->pPlayer)))
    {
        QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, 4);
        return;
    }
    if (bDone || (pQuestData->nInitNo >= 4 && !bSeen) || !pQuestData->bNotIntro)
        return;
    const int nIndex = g_000000014164C508[pQuestData->nInitNo];
    if (nIndex == -1 || (unsigned int)nIndex >= 8)
        return;
    QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, nIndex);
}
