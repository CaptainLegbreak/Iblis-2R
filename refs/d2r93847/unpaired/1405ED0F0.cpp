// 0x00000001405ED0F0  D2Game\src\Quests\a3q1.cpp
// From Iblis-Codex's ACT3Q1_Callback04_ItemPickedUp (1.14d 0x005B7970); offsets from the D2R disassembly.

struct D2GameStrc;
struct D2UnitStrc;

struct D2QuestGUIDStrc
{
    int nPlayerGUIDs[1];
};

struct D2QuestDataStrc
{
    int nQuestNo;                       // +0x00
    int pad0x04;
    D2GameStrc* pGame;                  // +0x08
    char pad0x10;
    unsigned char bNotIntro;            // +0x11
    char pad0x12[0x1C - 0x12];
    unsigned char nStatusFlags;         // +0x1C
    char pad0x1D[0x3C - 0x1D];
    D2QuestGUIDStrc tPlayerGUIDs;       // +0x3C
};

struct D2QuestArgStrc
{
    char pad0x00[0x18];
    D2UnitStrc* pPlayer;                // +0x18
};

typedef int(*QUESTUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

void QUESTS_DebugOutput(D2GameStrc* pGame, const char* szMessage, const char* szFile, int nLine);   // 0x00000001405182B0
void QUESTS_UnitIterate(D2QuestDataStrc* pQuest, int nIterateState, D2UnitStrc* pUnit, QUESTUNITITERATE pfIterate, bool bIterate);   // 0x0000000140517B40
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState, const char* szFile, int nLine);   // 0x0000000140517AB0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
void QUESTS_AddPlayerGUID(D2QuestGUIDStrc* pQuestGUID, int nPlayerGUID);   // 0x0000000140518E80
int ACT3Q1_UnitIterate_StatusCyclerEx(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405F1E50

// 0x00000001405ED0F0
void ACT3Q1_Callback04_ItemPickedUp(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    if (!pQuestData->bNotIntro)
    {
        return;
    }

    QUESTS_DebugOutput(pQuestData->pGame, "tome acquired", "D2Game\\src\\Quests\\a3q1.cpp", 560);
    pQuestData->nStatusFlags = 0;
    QUESTS_UnitIterate(pQuestData, 2, 0, ACT3Q1_UnitIterate_StatusCyclerEx, 1);
    QUESTS_StateDebug(pQuestData, 4, "D2Game\\src\\Quests\\a3q1.cpp", 571);

    QUESTS_AddPlayerGUID(&pQuestData->tPlayerGUIDs, UNITS_GetUnitId(pQuestArg->pPlayer, "D2Game\\src\\Quests\\a3q1.cpp", 572));
}
