// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2UnitStrc;
struct D2BitBufferStrc
{
    unsigned char* pBits;                   // 0x00
};
struct D2QuestDataStrc;
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pFirstQuest;           // 0x00
    int unk0x08;                            // 0x08
    int bReady;                             // 0x0C
    D2BitBufferStrc* pGlobalFlags;          // 0x10
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
};

struct D2GameStrc
{
    char unk0x00[0x170];
    int frame;                              // 0x170
    char unk0x174[0x2064];
    D2QuestInfoStrc* pQuestInfo;            // 0x21D8
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    void* unk0x08;
    D2UnitStrc* pTarget;                    // 0x10
    D2UnitStrc* pPlayer;                    // 0x18
    void* unk0x20;
    unsigned short nNPCNo;                  // 0x28
    char unk0x2A[0x6];
    unsigned short nMessageIndex;           // 0x30
};
struct D2QuestGUIDListStrc
{
    int aPlayerGUIDs[32];                   // 0x00
    unsigned short nCount;                  // 0x80
};
struct D2QuestDataStrc
{
    char unk0x00[0x1C];
    unsigned char nStatusFlags;             // 0x1C
    char unk0x1D[0x6];
    bool bOrmusActivated;                   // 0x23
    char unk0x24[0x1C4];
    D2QuestGUIDListStrc tOrmusPlayerGUIDs;  // 0x1E8
};
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState);   // 0x0000000140367AF0
void IteratePlayers(D2QuestDataStrc* pQuestData, int nState, int nUnused, void (*pfCallback)(), bool bFlag);   // 0x0000000140367870
void VisitPlayer();   // 0x000000014043F8B0
void sub_000000014036B620(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pTarget);   // 0x000000014036B620
int sub_00000001402CA820(D2BitBufferStrc* pQuestFlags, int nQuest, int nState);   // 0x00000001402CA820

inline int QUESTS_GetGlobalState(D2GameStrc* pGame, int nQuest, int nState)
{
    D2QuestInfoStrc* pQuestInfo = pGame->pQuestInfo;
    D2_ASSERT(pQuestInfo->bReady);
    return sub_00000001402CA820(pQuestInfo->pGlobalFlags, nQuest, nState);
}

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    return pQuestFlags->pBits[2 * nQuest + (nState >> 3)] & (1 << (nState & 7));
}

inline void QUESTRECORD_ClearQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    pQuestFlags->pBits[2 * nQuest + (nState >> 3)] &= ~(1 << (nState & 7));
}

inline int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}

inline void QUESTS_AddPlayerGUID(D2QuestGUIDListStrc* pList, int nPlayerGUID)
{
    if (pList->nCount >= 32)
        return;
    for (int i = 0; i < pList->nCount; ++i)
    {
        if (pList->aPlayerGUIDs[i] == nPlayerGUID)
            return;
    }
    pList->aPlayerGUIDs[pList->nCount] = nPlayerGUID;
    ++pList->nCount;
}

// What a player has just heard in a talk: Ormus' first message starts the quest, a message at its end closes it.
// 0x000000014043FD80
void ACT3Q6_Callback11_ScrollMessage(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    const unsigned short nNPCNo = pQuestArg->nNPCNo;
    const unsigned short nMessageIndex = pQuestArg->nMessageIndex;
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
    D2_ASSERT(pQuestFlags);
    const int bScroll = QUESTRECORD_GetQuestState(pQuestFlags, 22, 11);
    if (!bScroll && QUESTRECORD_GetQuestState(pQuestFlags, 22, 0))
        return;
    if (nNPCNo == 255 && nMessageIndex == 628)
    {
        if (QUESTS_GetGlobalState(pQuestArg->pGame, 17, 13) == 1)
            QUESTS_StateDebug(pQuestData, 2);
        else
            QUESTS_StateDebug(pQuestData, 3);
        pQuestData->bOrmusActivated = true;
        sub_000000014036B620(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
        return;
    }
    if (nMessageIndex >= 657 && nMessageIndex <= 663)
    {
        if (bScroll)
        {
            if (QUESTRECORD_GetQuestState(pQuestFlags, 22, 13))
            {
                pQuestData->nStatusFlags = 0;
                IteratePlayers(pQuestData, 13, 0, VisitPlayer, false);
                QUESTS_StateDebug(pQuestData, 7);
            }
            QUESTRECORD_ClearQuestState(pQuestFlags, 22, 11);
            QUESTS_AddPlayerGUID(&pQuestData->tOrmusPlayerGUIDs, UNITS_GetUnitId(pQuestArg->pPlayer));
        }
        sub_000000014036B620(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
    }
}
