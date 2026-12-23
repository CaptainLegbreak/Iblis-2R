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
struct D2QuestDataStrc
{
    int id;                                 // 0x000
    char unk0x04[0x08 - 0x04];
    D2GameStrc* pGame;                      // 0x008
    char unk0x10[0x11 - 0x10];
    bool bActive;                           // 0x011
    char unk0x12[0x14 - 0x12];
    unsigned char nInitNo;                  // 0x014
    char unk0x15[0x1E8 - 0x15];
    int nPlayerGUIDs[32];                   // 0x1E8
    unsigned short nPlayerCount;            // 0x268
    char unk0x26A[0x2F0 - 0x26A];
    int nQuestFilter;                       // 0x2F0
};
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
void QUESTS_InitScrollTextChain(D2QuestDataStrc* quest, D2TextHeaderStrc* text, unsigned short npcId, int startIndex);   // 0x0000000140365F90
extern const int g_000000014164C508[];   // 0x000000014164C508

__forceinline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    return pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7];
}
inline bool QUESTS_IsPlayerInList(const D2QuestDataStrc* pQuestData, int nUnitId)
{
    for (int i = 0; i < pQuestData->nPlayerCount; ++i)
    {
        if (pQuestData->nPlayerGUIDs[i] == nUnitId)
            return true;
    }
    return false;
}

// What an NPC has to say about the quest to a player whose record of quest 37 is done.
// 0x000000014038C660
void sub_000000014038C660(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestData->pGame, pQuestArg->pPlayer);
    D2_ASSERT(pQuestFlags);
    const int nQuest = pQuestData->nQuestFilter;
    const int bDone = QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 0);
    const int bSeen = QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 13);
    const int nNpcId = pQuestArg->pTarget ? pQuestArg->pTarget->dwClassId : -1;
    if (!QUESTRECORD_GetQuestState(pQuestFlags, 37, 0) && !QUESTRECORD_GetQuestState(pQuestFlags, 37, 1))
        return;
    int nIndex;
    if ((unsigned short)nNpcId == 0x200 && pQuestData->nInitNo == 1)
    {
        if (!QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 1) && !bDone)
            QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 0x200, 0);
        return;
    }
    if (QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 1))
        nIndex = (QUESTRECORD_GetQuestState(pQuestFlags, 38, 4) != 0) + 3;
    else if (QUESTS_IsPlayerInList(pQuestData, pQuestArg->pPlayer ? pQuestArg->pPlayer->dwUnitId : -1))
        nIndex = 4;
    else
    {
        if (bDone || (pQuestData->nInitNo >= 4 && !bSeen) || !pQuestData->bActive)
            return;
        nIndex = g_000000014164C508[pQuestData->nInitNo];
        if (nIndex == -1 || (unsigned int)nIndex >= 8)
            return;
    }
    QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, (unsigned short)nNpcId, nIndex);
}
