#include "D2Assert.h"
// Actual Codex a2q3.cpp1206/1218 and QUESTS.CPP570; ordinary TaintedSun quest/noncryptographic game seed.
struct D2SeedStrc{unsigned low,high;};
struct Control{char pad0[0x24];D2SeedStrc seed;};
struct D2GameStrc{char pad[0x21D8];Control*control;};
struct D2QuestDataStrc{char pad0[8];D2GameStrc*pGame;char p10;unsigned char bNotIntro,bActive,fLastState,fState;char p15[7];unsigned char nStatusFlags;char p1D[3];char ex0;unsigned char bDarkenTimerCreated,bDarknessApplied,bDarknessPending;};
struct D2QuestArgStrc{D2GameStrc*pGame;char p8[0x20];int nOldLevel;int unused;int nNewLevel;};
struct Unit {
    int type;
    int classId;
    int id;
};
struct PlayerList {
    int playerIds[32];
    unsigned short playerCount;
};
struct Quest {
    unsigned char reserved[488];
    PlayerList players;
};
struct Event {
    unsigned char reserved[24];
    Unit* player;
};

static __declspec(noinline) void QUESTS_QuickRemovePlayerGUID(Quest*,Event*);
// 0x000000014031FB10
static void QUESTS_QuickRemovePlayerGUID(Quest* quest, Event* event)
{
    if (quest->players.playerCount <= 0) return;
    int id = !event->player ? -1 : event->player->id;
    PlayerList* list = &quest->players;
    int count = list->playerCount;
    unsigned int i = 0;
    if (!count) return;
    int* player = list->playerIds;
    for (; (int)i < count; ++i, ++player) {
        if (*player == id)
            goto found;
    }
    return;
found:
    if (i != list->playerCount - 1)
        list->playerIds[(int)i] = list->playerIds[list->playerCount - 1];
    --list->playerCount;
}

struct Game;
using QuestUpdate=bool(*)(D2GameStrc*,D2QuestDataStrc*);
bool Darken(Game*,Quest*); // 0x00000001403B3DC0
bool CanStart(Quest*); // 0x00000001403B3F30
int UpdateState(D2GameStrc*,void*,void*); // 0x00000001403B4150
// iblis: differs typed player pointer has unchanged physical pointer ABI.
void QUESTS_CreateTimer(D2QuestDataStrc*,QuestUpdate,int); // 0x000000014031B570
void SUNIT_IterateUnitsOfType(D2GameStrc*,int,void*,int(*)(D2GameStrc*,void*,void*)); // 0x000000014032D5F0
// iblis: differs actual typed gameplay prefix/callback roles share legacy genericpointer ABI.
struct QuestGame_14031BB80;
void QUESTS_StateDebug(QuestGame_14031BB80* pGame, const char* szMessage);   // 0x000000014031BB80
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
__forceinline void QUESTS_StateDebug_Inline(D2QuestDataStrc* pQuest, int nState)
{
    QuestState_14031BB80* pQuestData = reinterpret_cast<QuestState_14031BB80*>(pQuest);
    char szMessage[128];
    pQuestData->nState = static_cast<unsigned char>(nState);
    FormatText_140093210(szMessage, "changing state to %d\n", nState);
    QUESTS_StateDebug(pQuestData->pGame, szMessage);
}
// Actual high-first SEED store order from93847 1405D3390.cpp40; full mathematical state matches primary004BC500.
inline unsigned long long Roll(D2SeedStrc*s){unsigned long long value=0x6AC690C5ull*s->low+s->high;s->high=(unsigned)(value>>32);s->low=(unsigned)value;return value;}
// Actual D2MOO D2Seed.h39/Items.cpp621/Objects.cpp1664 three-level return-width chain.
inline unsigned SEED_RollLimitedRandomNumber(D2SeedStrc*s,int max){if(max>0){if((max-1)&max)return (unsigned)Roll(s)%max;return Roll(s)&(max-1);}return 0;}
inline unsigned ITEMS_RollLimitedRandomNumber(D2SeedStrc*s,int max){return SEED_RollLimitedRandomNumber(s,max);}
inline int OBJECTS_RollRandomNumber(D2SeedStrc*s,int min,int max){return ITEMS_RollLimitedRandomNumber(s,max-min)+min;}
inline D2SeedStrc* QUESTS_GetGlobalSeed(D2GameStrc*g){auto control=g->control;D2_ASSERT(control);return &control->seed;}
inline void ACT2Q3_CreateDarkenTimer(D2QuestDataStrc*q){if(!q->fState&&!q->bDarkenTimerCreated){auto seed=QUESTS_GetGlobalSeed(q->pGame);QUESTS_CreateTimer(q,reinterpret_cast<QuestUpdate>(Darken),OBJECTS_RollRandomNumber(seed,15,17));q->bDarkenTimerCreated=1;}}
// 0x00000001403B4000
void ACT2Q3_Callback03_ChangedLevel(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    const int nNewLevel = pQuestArg->nNewLevel;
    const int nOldLevel = pQuestArg->nOldLevel;
    auto pQuestDataEx=pQuestData;

    if ((nNewLevel == 0x2C || nNewLevel == 0x2D) && !pQuestData->fState && pQuestData->bNotIntro == 1)
    {
        ACT2Q3_CreateDarkenTimer(pQuestData);
    }

    if (nNewLevel == 0x28 && pQuestDataEx->bDarknessPending == 1 && CanStart(reinterpret_cast<Quest*>(pQuestData)))
    {
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, 0, UpdateState);
        pQuestDataEx->bDarknessPending = 0;
    }

    if (nOldLevel == 0x28)
    {
        QUESTS_QuickRemovePlayerGUID(reinterpret_cast<Quest*>(pQuestData),reinterpret_cast<Event*>(pQuestArg));
        if (pQuestData->fState == 2)
        {
            QUESTS_StateDebug_Inline((D2QuestDataStrc*)(reinterpret_cast<Quest*>(pQuestData)), 3);
        }
    }
}
