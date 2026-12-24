#include "D2Assert.h"
typedef unsigned char uint8_t;
struct TombMisc
{
    char unknown[0x120];
    int nStaffTombLevel;
};
struct Drlg
{
    char unknown[0x70];
    TombMisc* misc;
};
struct Act
{
    char unknown[8];
    Drlg* drlg;
};
struct D2GameStrc
{
    char unknown[0x190];
    Act* actII;
};
// non-original: align the actual two-DWORD callback context as one QWORD, matching its observed QWORD reset.
struct alignas(8) Count
{
    int levelId;
    int units;
};
struct D2UnitStrc
{
    int type, classId, id;
};
struct PlayerList
{
    int playerIds[32];
    unsigned short playerCount;
};
struct D2BitBufferStrc
{
};
struct D2QuestArgStrc
{
    D2GameStrc* pGame; // 0x00
    char unk0x08[0x18 - 0x08];
    D2UnitStrc* pPlayer; // 0x18
    char unk0x20[0x28 - 0x20];
    int nOldLevel; // 0x28
    char unk0x2C[0x30 - 0x2C];
    int nNewLevel; // 0x30
};
struct D2QuestDataStrc
{
    char unk0x00[0x08];
    D2GameStrc* pGame; // 0x08
    char unk0x10[0x11 - 0x10];
    bool bNotIntro;  // 0x11
    bool bActive;    // 0x12
    uint8_t nState;  // 0x13
    uint8_t nInitNo; // 0x14
    char unk0x15[0x1C - 0x15];
    uint8_t nStatusFlags; // 0x1C
    char unk0x1D[0x21 - 0x1D];
    unsigned char b21;
    char unk22[0x31 - 0x22];
    unsigned char exitHandled;
    char unk32[0x54 - 0x32];
    int nStaffTombLevel;
    char unk58[5];
    unsigned char b5D;
    char unk5E[0x1E8 - 0x5E];
    PlayerList players;
    char unk26C[0x2F0 - 0x26C];
    int nQuest; // 0x2F0
};
typedef int (*SUNIT_IterateCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);
D2BitBufferStrc* sub_00000001402C4E80(D2GameStrc* pGame, D2UnitStrc* pPlayer); // 0x00000001402C4E80
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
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
// iblis: differs takes the quest tree's D2QuestDataStrc, the record its definition calls Quest
// Actual full matched quest GUID-removal body; private noinline exposes genuine preserved registers.
static __declspec(noinline) void sub_000000014031FB10(D2QuestDataStrc*, D2QuestArgStrc*);
// 0x000000014031FB10
static void sub_000000014031FB10(D2QuestDataStrc* quest, D2QuestArgStrc* event)
{
    if (quest->players.playerCount <= 0)
        return;
    int id = !event->pPlayer ? -1 : event->pPlayer->id;
    PlayerList* list = &quest->players;
    int count = list->playerCount;
    unsigned int i = 0;
    if (!count)
        return;
    int* player = list->playerIds;
    for (; (int)i < count; ++i, ++player)
    {
        if (*player == id)
            goto found;
    }
    return;
found:
    if (i != list->playerCount - 1)
        list->playerIds[(int)i] = list->playerIds[list->playerCount - 1];
    --list->playerCount;
}

void SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, D2UnitStrc* pUnit, SUNIT_IterateCallback pfCallback); // 0x000000014032D5F0
// iblis: differs declared on the quest tree's game and unit types, with the three-argument unit callback it calls

int sub_00000001403B7E30(D2GameStrc*, D2UnitStrc*);                                         // 0x1403B7E30
int sub_00000001403B7DB0(D2GameStrc*, D2UnitStrc*);                                         // 0x1403B7DB0
int sub_00000001403B7EB0(D2GameStrc*, D2UnitStrc*);                                         // 0x1403B7EB0
void sub_00000001402C7200(D2GameStrc*, D2UnitStrc*, Count*);                                // 0x1402C7200
struct Game_1403C2B40;
struct Unit_1403C2B40;
void sub_000000014032D800(Game_1403C2B40*, void(*)(Game_1403C2B40*,Unit_1403C2B40*,Unit_1403C2B40*), Unit_1403C2B40*);   // 0x14032D800
// iblis: differs the same parameters, under the types this unit uses
// Dungeon.cpp/DRLG getter API, D2R staff tomb moved to the misc subobject, nullable DRLG and misc.
inline int TombLevel(Act* act)
{
    auto drlg = act->drlg;
    if (drlg)
    {
        auto misc = drlg->misc;
        if (misc)
            return misc->nStaffTombLevel;
    }
    return 0;
}
inline void UnitIterate(D2QuestDataStrc* q, unsigned char state, bool iterate)
{
    q->nStatusFlags = 0;
    q->nState = state;
    if (iterate)
        SUNIT_IterateUnitsOfType(q->pGame, 0, nullptr, reinterpret_cast<SUNIT_IterateCallback>(sub_00000001403B7DB0));
}
// non-original: explicit generic callback adapters retain the original zero context argument; canonical callbacks have two formals.
// Primary Codex a2q6.cpp ACT2Q6_Callback03_ChangedLevel; actual retail living-player branches retained.
// 0x1403B8F30
void sub_00000001403B8F30(D2QuestDataStrc* q, D2QuestArgStrc* e)
{ D2QuestDataStrc* l_q = q;
    const int level = e->nNewLevel;
    if (level < 40 || level >= 75)
        return;
    const int old = e->nOldLevel;
    if (old == 40)
        sub_000000014031FB10(l_q, e);
    if (!l_q->bNotIntro)
        return;
    if (!l_q->b21)
    {
        if (!l_q->nStaffTombLevel)
            l_q->nStaffTombLevel = TombLevel(e->pGame->actII);
        const int tomb = l_q->nStaffTombLevel;
        if (!tomb)
            return;
        if (level == tomb)
        {
            if (l_q->nInitNo == 2)
                return;
            QUESTS_StateDebug_Inline(l_q, 2);
            if (l_q->nState <= 1)
                UnitIterate(l_q, 2, false);
            reinterpret_cast<SUNIT_IterateCallback>(sub_00000001403B7E30)(e->pGame, e->pPlayer, nullptr);
            return;
        }
        if (level == 46)
        {
            if (!l_q->nInitNo)
            {
                QUESTS_StateDebug_Inline(l_q, 2);
                reinterpret_cast<SUNIT_IterateCallback>(sub_00000001403B7E30)(e->pGame, e->pPlayer, nullptr);
            }
            if (!l_q->nState)
                UnitIterate(l_q, 1, true);
            goto exitLevel;
        }
    }
    if (level == 73)
    {
        if (l_q->nInitNo <= 1)
        {
            QUESTS_StateDebug_Inline(l_q, 2);
            if (l_q->nState <= 1)
            {
                UnitIterate(l_q, 2, false);
                reinterpret_cast<SUNIT_IterateCallback>(sub_00000001403B7E30)(e->pGame, e->pPlayer, nullptr);
            }
        }
        if (!l_q->b5D)
        {
            Count count = {};
            count.levelId = 73;
            ((void (*)(D2GameStrc*, void(*)(D2GameStrc*,D2UnitStrc*,Count*), Count*))sub_000000014032D800)(e->pGame, sub_00000001402C7200, &count);
            if (count.units < 1 && l_q->nState >= 11)
                l_q->b5D = 1;
        }
    }
exitLevel:
    if (old == 73 && l_q->nState >= 4 && !l_q->exitHandled)
    {
        Count count = {};
        count.levelId = old;
        ((void (*)(D2GameStrc*, void(*)(D2GameStrc*,D2UnitStrc*,Count*), Count*))sub_000000014032D800)(e->pGame, sub_00000001402C7200, &count);
        if (!count.units)
        {
            SUNIT_IterateUnitsOfType(e->pGame, 0, nullptr, reinterpret_cast<SUNIT_IterateCallback>(sub_00000001403B7EB0));
            l_q->exitHandled = 1;
        }
    }
}
