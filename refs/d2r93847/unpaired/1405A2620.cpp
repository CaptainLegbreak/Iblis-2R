// 0x00000001405A2620  D2Game\src\Quests\a2q0.cpp
// Based on Iblis-Codex ACT2Q0_Callback10_PlayerLeavesGame (1.14d 0x005987B0) and the verified ACT5Q5 callback (0x14054EF30): drops the
// leaving player's GUID from the quest's list. D2R hands the quest's own data, whose GUID list is at +0x20.
struct D2UnitStrc;

struct D2QuestGUIDStrc
{
    unsigned int nPlayerGUIDs[32];
    unsigned short nPlayerCount;
};

struct D2Act2Quest0Strc
{
    char _unk0x00[0x20];
    D2QuestGUIDStrc tPlayerGUIDs;                    // +0x20
};

struct D2QuestArgStrc
{
    char _unk0x00[0x18];
    D2UnitStrc* pPlayer;
};

int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x000000014034A330
int QUESTS_FastRemovePlayerGUID(D2QuestGUIDStrc* pGUIDs, int nUnitGUID); // 0x0000000140517F30

// 0x00000001405A2620
void ACT2Q0_Callback10_PlayerLeavesGame(D2Act2Quest0Strc* pQuestDataEx, D2QuestArgStrc* pQuestArg)
{
#line 107 "D2Game\\src\\Quests\\a2q0.cpp"
    QUESTS_FastRemovePlayerGUID(&pQuestDataEx->tPlayerGUIDs, UNITS_GetUnitId(pQuestArg->pPlayer, __FILE__, __LINE__));
}
