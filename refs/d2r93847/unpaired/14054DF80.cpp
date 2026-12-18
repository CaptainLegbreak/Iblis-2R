// 0x000000014054DF80  Source/D2Game/Quests/a5q4.cpp
// Based on Iblis-Codex ACT5Q4_Callback08_MonsterKilled (Source/D2Game/QUESTS/a5q4.cpp): Nihlathak is dead; the quest
// records his room, updates every player (reward pending, party goal, completion flag and sound), sets the global
// state, triggers the quest effect, steps to state 4 and starts the status timer once. In D2R the quest's extra data
// sits inside the quest object at +0x20.
struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct D2Act5Quest4Strc
{
    char _unk0x00[0x85];
    unsigned char bTimerActive;                      // +0x85
    char _unk0x86[0xA];
    D2ActiveRoomStrc* pRoom;                         // +0x90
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
    D2Act5Quest4Strc tQuestDataEx;                   // +0x20
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                               // +0x00
    char _unk0x08[0x8];
    D2UnitStrc* pTarget;                             // +0x10
};

typedef int (*QUESTUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);
typedef int (*QUESTTIMER)(D2GameStrc* pGame, D2QuestDataStrc* pQuestData);

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nType, void* pArg, QUESTUNITITERATE pfIterate);   // 0x0000000140490DE0
int sub_000000014054E2B0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x000000014054E2B0
int sub_000000014054E4A0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x000000014054E4A0
int sub_000000014054E400(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x000000014054E400
int sub_000000014054E510(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x000000014054E510
void QUESTS_SetGlobalState(D2GameStrc* pGame, int nQuestId, int nState);   // 0x00000001405181C0
void QUESTS_TriggerFX(D2GameStrc* pGame, unsigned char nFX);   // 0x0000000140517DB0
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState, const char* szFile, int nLine);   // 0x0000000140517AB0
void QUESTS_CreateTimer(D2QuestDataStrc* pQuestData, QUESTTIMER pfTimer, int nTicks);   // 0x0000000140518680
int sub_000000014054AED0(D2GameStrc* pGame, D2QuestDataStrc* pQuestData);   // 0x000000014054AED0

// 0x000000014054DF80
void ACT5Q4_Callback08_MonsterKilled(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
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

    D2Act5Quest4Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    pQuestDataEx->pRoom = pRoom;

    SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_000000014054E2B0);
    SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, sub_000000014054E4A0);
    SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, sub_000000014054E400);
    SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, sub_000000014054E510);

    QUESTS_SetGlobalState(pQuestData->pGame, 0x26, 0xD);
    QUESTS_TriggerFX(pQuestData->pGame, 0x11);
#line 537 "D2Game\\src\\Quests\\a5q4.cpp"
    QUESTS_StateDebug(pQuestData, 4, __FILE__, __LINE__);

    if (!pQuestDataEx->bTimerActive)
    {
        pQuestDataEx->bTimerActive = 1;
        QUESTS_CreateTimer(pQuestData, sub_000000014054AED0, 8);
    }
}
