// 0x00000001405DF3D0  D2Game\src\Quests\a1q3.cpp
// Based on Iblis-Codex ACT1Q3_Callback10_PlayerLeavesGame (1.14d 0x00591A60) and the verified ACT5Q5 callback (0x14054EF30): drops the
// leaving player's GUID from the quest's list. D2R hands the quest's own data, whose quest struct sits at +0x20 (GUID list +0x34).
struct D2UnitStrc;

struct D2QuestGUIDStrc
{
    unsigned int nPlayerGUIDs[32];
    unsigned short nPlayerCount;
};

struct D2Act1Quest3Strc
{
    char _unk0x00[0x14];
    D2QuestGUIDStrc tPlayerGUIDs;                    // +0x14 (as the verified 0x1405DF6F0)
};

struct D2Act1Quest3Owner
{
    char _unk0x00[0x20];
    D2Act1Quest3Strc tQuest;                         // +0x20
};

struct D2QuestArgStrc
{
    char _unk0x00[0x18];
    D2UnitStrc* pPlayer;
};

int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x000000014034A330
int QUESTS_FastRemovePlayerGUID(D2QuestGUIDStrc* pGUIDs, int nUnitGUID); // 0x0000000140517F30

// 0x00000001405DF3D0
void ACT1Q3_Callback10_PlayerLeavesGame(D2Act1Quest3Owner* pQuestDataEx, D2QuestArgStrc* pQuestArg)
{
#line 568 "D2Game\\src\\Quests\\a1q3.cpp"
    QUESTS_FastRemovePlayerGUID(&pQuestDataEx->tQuest.tPlayerGUIDs, UNITS_GetUnitId(pQuestArg->pPlayer, __FILE__, __LINE__));
}
