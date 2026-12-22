// iblis: std:c++17
#include "D2Assert.h"
typedef unsigned char uint8_t;

struct D2GameStrc;
struct D2QuestDataStrc;
typedef bool (*QUESTCALLBACK_140426D50)(D2QuestDataStrc* pQuest, int nQuestId);

struct D2QuestDataStrc
{
    int id;                           // 0x00
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x11 - 0x10];
    bool bNotIntro;                         // 0x11
    char unk0x12[0x14 - 0x12];
    uint8_t nInitNo;                         // 0x14
    char unk0x15[0x18 - 0x15];
    int nLinkedQuest;                       // 0x18
    char unk0x1C[0x308 - 0x1C];
    QUESTCALLBACK_140426D50 pfnCallback;     // 0x308
    D2QuestDataStrc* next;                 // 0x310
};

struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x00
};

struct D2GameStrc
{
    char pad0x00[0x21D8];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};

extern int questDebug;   // 0x0000000141D70684
void LogQuest(D2GameStrc* pGame, const char* szMessage, int nLength, int nLevel);   // 0x000000014033F500
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState);   // 0x0000000140367AF0
// iblis: differs takes the quest tree's D2QuestDataStrc, the record its definition calls Quest

inline D2QuestDataStrc* QUESTS_GetQuest_140426D50(int nQuest, D2GameStrc* pGame)
{
    D2QuestInfoStrc* pControl = pGame->pQuestControl;
    D2_ASSERT(nQuest >= 0);
    if (!pControl)
        return nullptr;
    for (D2QuestDataStrc* pOther = pControl->pLastQuest; pOther; pOther = pOther->next)
    {
        if (pOther->id == nQuest)
            return pOther;
    }
    return nullptr;
}

// Starts the quest when it is fresh and past the intro (logging and recording state 1); otherwise, when it is done
// (state 6) or still in its intro, hands it to the linked quest's callback.
// 0x0000000140426D50
bool sub_0000000140426D50(D2QuestDataStrc* pQuest)
{
    if (pQuest->nInitNo == 0)
    {
        if (pQuest->bNotIntro == 1)
        {
            if (questDebug)
                LogQuest(pQuest->pGame, "Started quest", 13, 4);
            QUESTS_StateDebug(pQuest, 1);
            return true;
        }
    }
    else if (pQuest->nInitNo == 6)
    {
        goto Linked;
    }
    if (pQuest->bNotIntro)
        return true;

Linked:
    D2QuestDataStrc* pOther = QUESTS_GetQuest_140426D50(pQuest->nLinkedQuest, pQuest->pGame);
    if (!pOther)
        return false;
    return pOther->pfnCallback(pOther, pQuest->nLinkedQuest);
}
