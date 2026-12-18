// Ancients quest callback, based on D2MOO A5Q5.cpp's ACT5Q5_Callback10_PlayerLeavesGame.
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

// 0x000000014054EF30
void ACT5Q5_Callback10_PlayerLeavesGame(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
#line 635 "D2Game\\src\\Quests\\a5q5.cpp"
    QUESTS_FastRemovePlayerGUID(&pQuestData->tQuestPlayerGUIDs, UNITS_GetUnitId(pQuestArg->pPlayer, __FILE__, __LINE__));
}
