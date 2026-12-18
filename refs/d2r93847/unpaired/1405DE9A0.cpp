// Quest callback: removes the leaving player's GUID from the quest's player list (D2MOO's
// ACT1Q2_Callback10_PlayerLeavesGame shape, as the verified 0x14054EF30).
// D2R's UNITS_GetUnitId handles a null unit and takes source-location diagnostics.
struct D2UnitStrc;

struct D2QuestGUIDStrc
{
    unsigned int nPlayerGUIDs[32];
    unsigned short nPlayerCount;
};

struct D2QuestDataStrc
{
    char _unk0x000[0x1E8];
    D2QuestGUIDStrc tQuestPlayerGUIDs;
};

struct D2QuestArgStrc
{
    char _unk0x00[0x18];
    D2UnitStrc* pPlayer;
};

int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x000000014034A330
int QUESTS_FastRemovePlayerGUID(D2QuestGUIDStrc* pGUIDs, int nUnitGUID); // 0x0000000140517F30

// 0x00000001405DE9A0
void ACT1Q2_Callback10_PlayerLeavesGame(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
#line 262 "D2Game\\src\\Quests\\a1q2.cpp"
    QUESTS_FastRemovePlayerGUID(&pQuestData->tQuestPlayerGUIDs, UNITS_GetUnitId(pQuestArg->pPlayer, __FILE__, __LINE__));
}
