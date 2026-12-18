// 0x000000014054B750  Source/D2Game/Quests/a5q1.cpp
// Based on Iblis-Codex ACT5Q1_Callback08_MonsterKilled (Source/D2Game/QUESTS/a5q1.cpp): Shenk is dead; the quest records
// his room, updates every player (reward pending, party goal, completion flag and sound), sets the global state,
// triggers the quest effect and, below state 3, cycles the players' status. In D2R the quest's extra data sits inside
// the quest object at +0x20.
struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct D2Act5Quest1Strc
{
    char _unk0x00[0x8];
    D2ActiveRoomStrc* pRoom;                         // +0x08
};

struct D2QuestDataStrc
{
    char _unk0x00[0x8];
    D2GameStrc* pGame;                               // +0x08
    char _unk0x10[0x1];
    unsigned char bNotIntro;                         // +0x11
    char _unk0x12[0x1];
    unsigned char fLastState;                        // +0x13
    char _unk0x14[0x8];
    unsigned char nStatusFlags;                      // +0x1C
    char _unk0x1D[0x3];
    D2Act5Quest1Strc tQuestDataEx;                   // +0x20
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                               // +0x00
    char _unk0x08[0x8];
    D2UnitStrc* pTarget;                             // +0x10
};

typedef int (*QUESTUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nType, void* pArg, QUESTUNITITERATE pfIterate);   // 0x0000000140490DE0
int sub_000000014054BC00(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x000000014054BC00
int sub_000000014054BB30(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x000000014054BB30
int sub_000000014054BA90(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x000000014054BA90
int sub_000000014054BBA0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x000000014054BBA0
void QUESTS_SetGlobalState(D2GameStrc* pGame, int nQuestId, int nState);   // 0x00000001405181C0
void QUESTS_TriggerFX(D2GameStrc* pGame, unsigned char nFX);   // 0x0000000140517DB0
void QUESTS_UnitIterate(D2QuestDataStrc* pQuest, int nIterateState, D2UnitStrc* pUnit, QUESTUNITITERATE pfIterate, bool bIterate);   // 0x0000000140517B40
int sub_00000001405506A0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405506A0

// 0x000000014054B750
void ACT5Q1_Callback08_MonsterKilled(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    if (!pQuestData->bNotIntro)
    {
        return;
    }

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pQuestArg->pTarget);
    if (!pRoom)
    {
        return;
    }

    D2Act5Quest1Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    pQuestDataEx->pRoom = pRoom;

    SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_000000014054BC00);
    SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, sub_000000014054BB30);
    SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, sub_000000014054BA90);
    SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, sub_000000014054BBA0);

    QUESTS_SetGlobalState(pQuestData->pGame, 0x23, 0xD);
    QUESTS_TriggerFX(pQuestData->pGame, 0xF);

    if (pQuestData->fLastState < 3)
    {
        pQuestData->nStatusFlags = 0;
        QUESTS_UnitIterate(pQuestData, 3, nullptr, sub_00000001405506A0, 1);
    }
}
