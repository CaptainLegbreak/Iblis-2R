#include "D2Assert.h"

struct D2QuestDataStrc;
typedef void (*QuestCallback_1403B60E0)(D2QuestDataStrc* pQuest);

struct D2QuestDataStrc
{
    int id;                                 // 0x00
    char unk0x04[0x308 - 0x4];
    QuestCallback_1403B60E0 pfnCallback;    // 0x308
    D2QuestDataStrc* next;                  // 0x310
};
struct QuestList
{
    D2QuestDataStrc* first;                 // 0x00
};
struct Game
{
    unsigned char reserved[260];
    unsigned char padding[8403];
    QuestList* quests;                      // 0x21D8
};
struct Quest
{
    int id;                                 // 0x00
    Game* game;                             // 0x08
    unsigned char reserved;                 // 0x10
    unsigned char active;                   // 0x11
    unsigned char reserved2;                // 0x12
    unsigned char lastState;                // 0x13
    unsigned char state;                    // 0x14
    unsigned char reserved3[3];             // 0x15
    int nTargetQuest;                       // 0x18
};

struct QuestGame_14031BB80;
void LogQuest(QuestGame_14031BB80* pGame, const char* szMessage);   // 0x000000014031BB80
// iblis: differs the state logger paired with this address is inlined here; this is the function it calls
void FormatText_140093210(char* szBuffer, const char* szFormat, ...);   // 0x0000000140093210
// iblis: differs a formatter whose arguments vary
struct QuestState_14031BB80
{
    int nQuestId;                           // 0x00
    QuestGame_14031BB80* pGame;                              // 0x08
    char unk0x10[0x14 - 0x10];
    unsigned char nState;                   // 0x14
};
// inlined here (its source is refs/d2r95032/140367AF0.cpp; the length and the level are gone in this build)
__forceinline void QUESTS_StateDebug(D2QuestDataStrc* pQuest, int nState)
{
    QuestState_14031BB80* pQuestData = reinterpret_cast<QuestState_14031BB80*>(pQuest);
    char szMessage[128];
    pQuestData->nState = static_cast<unsigned char>(nState);
    FormatText_140093210(szMessage, "changing state to %d\n", nState);
    LogQuest(pQuestData->pGame, szMessage);
}

// Quest callback: when the quest is active and still at state 0, move it to state 1 and run the target quest's callback.
// 0x00000001403B60E0
bool sub_00000001403B60E0(Quest* pQuestData)
{
    if (!pQuestData->state && pQuestData->active == 1)
    {
        QUESTS_StateDebug((D2QuestDataStrc*)pQuestData, 1);
        int nTarget = pQuestData->nTargetQuest;
        QuestList* pList = pQuestData->game->quests;
        D2_ASSERT(nTarget >= 0);
        if (pList)
        {
            for (D2QuestDataStrc* pQuest = pList->first; pQuest; pQuest = pQuest->next)
            {
                if (pQuest->id == nTarget)
                {
                    pQuest->pfnCallback(pQuest);
                    break;
                }
            }
        }
    }
    return true;
}
