#include "D2Assert.h"
// Ported from D2R 93847 0x000000014054E6E0 by tools/port93847.py (pair: shared callees, high). The 93847 comments below are kept.
// UNPAIRED markers (put this build's address there): 0x0000000140325C50, 0x000000014054F030, 0x0000000140550920
// INLINE? 0x0000000140325C50 has no pair here, and 93847 verified it: refs/d2r93847/inline/140325C50.cpp. If the original has no call where this one is called, LTCG inlined it: define it `inline` (no marker) with that body.
// INLINE? 0x000000014054F030 has no pair here, and 93847 verified it: refs/d2r93847/inline/14054F030.cpp. If the original has no call where this one is called, LTCG inlined it: define it `inline` (no marker) with that body.
// Adapted from Iblis-Codex ACT5Q5_Callback03_ChangedLevel (1.14d, Source/D2Game/Quests/a5q5.cpp) and D2MOO (MIT).
struct D2UnitStrc;
struct D2BitBufferStrc;

struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nDifficulty;                       // +0x104
};

struct D2PlayerDataStrc
{
    char _unk0x00[0x40];
    D2BitBufferStrc* pQuestData[3];                  // +0x40
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                               // +0x00
    void* _unk0x08;
    D2UnitStrc* pTarget;                             // +0x10
    D2UnitStrc* pPlayer;                             // +0x18
    void* _unk0x20;
    int nOldLevel;                                   // +0x28
    int _unk0x2C;
    int nNewLevel;                                   // +0x30
};

struct D2Act5Quest5Strc
{
    unsigned char bAncientsDefeated;                 // +0x00
    char _unk0x01[0x57];
    unsigned char bSummitDoorInitialized;            // +0x58
    char _unk0x59[0x3];
    int nSummitDoorGUID;                             // +0x5C
    int nSummitDoorObjectMode;                       // +0x60
};

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    int _unk0x04;
    D2GameStrc* pGame;                               // +0x08
    char _unk0x10[0x1];
    unsigned char bNotIntro;                         // +0x11
    char _unk0x12[0x1];
    unsigned char nState;                        // +0x13
    unsigned char nInitNo;                            // +0x14
    char _unk0x15[0x7];
    unsigned char nStatusFlags;                      // +0x1C
    char _unk0x1D[0x3];
    D2Act5Quest5Strc tQuestDataEx;                   // +0x20
    char _unk0x84[0x26C];
    int nQuest;                                    // +0x2F0
};

typedef int(*QUESTUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

struct Owner_14030DF30;struct Unit_14030DF30;
void* sub_000000014030DF30(Owner_14030DF30*,Unit_14030DF30*); // 0x000000014030DF30
void UNITS_ChangeAnimMode(D2UnitStrc*,int); // 0x000000014027F320
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc*,int,void*,QUESTUNITITERATE); // 0x0000000140378CE0
void QUESTS_StateDebug(D2QuestDataStrc*,int); // 0x0000000140367AF0

int Status(D2GameStrc*,D2UnitStrc*,void*); // 0x000000014038D2D0
// iblis: differs called back through QUESTUNITITERATE, which passes a third argument; the recorded function doesn't read it
int Update(D2GameStrc*,D2UnitStrc*,void*); // 0x000000014038D8F0
// iblis: differs called back through QUESTUNITITERATE, which passes a third argument; the recorded function doesn't read it
inline void Cycle(D2QuestDataStrc* q,unsigned char state){q->nState=state;SUNIT_IterateUnitsOfType(q->pGame,0,nullptr,Status);}
// Returns the head of the unit hash bucket for a unit type and GUID (128 buckets per type), or null for an unknown
// type. The game keeps the lists in the order players, monsters, objects, items, missiles.
struct D2UnitStrc;
struct HashGame
{
    char _unk0x00[0x2230];
    D2UnitStrc* pPlayerList[128];       // 0x2230
    D2UnitStrc* pMonsterList[128];      // 0x2630
    D2UnitStrc* pObjectList[128];       // 0x2A30
    D2UnitStrc* pItemList[128];         // 0x2E30
    D2UnitStrc* pMissileList[128];      // 0x3230
};

__declspec(noinline)
// 0x0000000140377260
static D2UnitStrc** sub_0000000140377260(int nUnitType, HashGame* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

struct D2UnitStrc{int type;int cls;int id;char pad[0x14C];D2UnitStrc* next;};
inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* game,int type,int id){D2_ASSERT(game);auto bucket=sub_0000000140377260(type,(HashGame*)game,(unsigned)id);if(bucket)for(auto unit=*bucket;unit;unit=unit->next)if(unit->id==id)return unit;return nullptr;}
struct Game;
struct QuickUnit {
    int type;
    int classId;
    int id;
};
struct PlayerList {
    int playerIds[32];
    unsigned short playerCount;
};
struct QuickQuest {
    unsigned char reserved[488];
    PlayerList players;
};
struct QuickEvent {
    unsigned char reserved[24];
    QuickUnit* player;
};

__declspec(noinline)
// 0x000000014036AF00
static void sub_000000014036AF00(QuickQuest* quest, QuickEvent* event)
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
// The quest-record bit test (QUESTRECORD_GetQuestState), inlined by LTCG: its arguments are read before its assert.
inline int QUESTRECORD_GetQuestState_14038EB80(unsigned char** pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    return ((*pQuestFlags)[((long long)(int)((nQuest << 4) + nState)) >> 3] >> (((nQuest << 4) + nState) & 7)) & 1;
}

// 0x000000014038EB80
void ACT5Q5_Callback03_ChangedLevel(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2Act5Quest5Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    const int nNewLevel = pQuestArg->nNewLevel;
    if (pQuestArg->nOldLevel == 109)
    {
        sub_000000014036AF00((QuickQuest*)pQuestData,(QuickEvent*)pQuestArg);
        if (!pQuestData->bNotIntro)
        {
            return;
        }

        if (pQuestData->nInitNo == 2)
        {
            D2UnitStrc* pPlayer = pQuestArg->pPlayer;
            D2GameStrc* pGame = pQuestArg->pGame;
            unsigned char** pQuestFlags = (unsigned char**)sub_000000014030DF30((Owner_14030DF30*)pGame, (Unit_14030DF30*)pPlayer);
            if (QUESTRECORD_GetQuestState_14038EB80(pQuestFlags, pQuestData->nQuest, 0))
            {
                return;
            }

            QUESTS_StateDebug(pQuestData,3);
            if (pQuestData->nState != 1)
            {
                pQuestData->nStatusFlags = 0;
                Cycle(pQuestData,1);
            }

            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, Update);
        }
    }

    if (nNewLevel == 120)
    {
        unsigned char bUpdate = 0;
        if (pQuestData->nState < 2 && pQuestData->nInitNo > 2)
        {
            pQuestData->nStatusFlags = 0;
            Cycle(pQuestData,2);
            bUpdate = 1;
        }

        if (pQuestData->nInitNo < 3)
        {
            QUESTS_StateDebug(pQuestData,3);
            bUpdate = 1;
        }

        if (bUpdate)
        {
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, Update);
        }

        if (!pQuestDataEx->bAncientsDefeated && pQuestDataEx->bSummitDoorInitialized)
        {
            D2UnitStrc* pSummitDoor = SUNIT_GetServerUnit(pQuestData->pGame, 2, pQuestDataEx->nSummitDoorGUID);
            if (pSummitDoor && pQuestDataEx->nSummitDoorObjectMode == 0)
            {
                pQuestDataEx->nSummitDoorObjectMode = 2;
                UNITS_ChangeAnimMode(pSummitDoor, 1);
            }
        }
    }
}
