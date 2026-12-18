// 0x00000001405E2F10  Source/D2Game/Quests/a1q4.cpp
// Based on Iblis-Codex ACT1Q4_ResetInifussTree (Source/D2Game/QUESTS/a1q4.cpp): the Tree of Inifuss (object 30) returns
// to mode 0, the players' status cycles, the quest steps to state 3 and the tree's mode is cleared (then every
// player's quest flags update when the tree was set up). In D2R the quest's extra data sits inside the quest object
// at +0x20.
struct D2GameStrc;
struct D2UnitStrc;

typedef int (*QUESTUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

struct D2Act1Quest4Strc
{
    char _unk0x00[0x30];
    int nInifussTreeGUID;                            // +0x30
    char _unk0x34[0x13];
    unsigned char bInifussTreeInitialized;           // +0x47
    char _unk0x48[0x10];
    int nInifussTreeObjectMode;                      // +0x58
};

struct D2QuestDataStrc
{
    char _unk0x00[0x8];
    D2GameStrc* pGame;                               // +0x08
    char _unk0x10[0xC];
    unsigned char nStatusFlags;                      // +0x1C
    char _unk0x1D[0x3];
    D2Act1Quest4Strc tQuestDataEx;                   // +0x20
};

D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
void QUESTS_UnitIterate(D2QuestDataStrc* pQuest, int nIterateState, D2UnitStrc* pUnit, QUESTUNITITERATE pfIterate, bool bIterate);   // 0x0000000140517B40
int sub_00000001405E2D40(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405E2D40
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState, const char* szFile, int nLine);   // 0x0000000140517AB0
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nType, void* pArg, QUESTUNITITERATE pfIterate);   // 0x0000000140490DE0
int ACT1Q4_UnitIterate_UpdateQuestStateFlags(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405E0580

// 0x00000001405E2F10
void ACT1Q4_ResetInifussTree(D2QuestDataStrc* pQuestData)
{
    D2Act1Quest4Strc* pQuestDataEx = &pQuestData->tQuestDataEx;

    if (pQuestDataEx->bInifussTreeInitialized == 1)
    {
        D2UnitStrc* pInifussTree = SUNIT_GetServerUnit(pQuestData->pGame, 2, pQuestDataEx->nInifussTreeGUID);
#line 781 "D2Game\\src\\Quests\\a1q4.cpp"
        if (pInifussTree && UNITS_GetUnitClassId(pInifussTree, __FILE__, __LINE__) == 0x1E)
        {
            UNITS_ChangeAnimMode(pInifussTree, 0);
        }

        pQuestData->nStatusFlags = 0;
        QUESTS_UnitIterate(pQuestData, 1, nullptr, sub_00000001405E2D40, true);
#line 787 "D2Game\\src\\Quests\\a1q4.cpp"
        QUESTS_StateDebug(pQuestData, 3, __FILE__, __LINE__);
        pQuestDataEx->nInifussTreeObjectMode = 0;
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, ACT1Q4_UnitIterate_UpdateQuestStateFlags);
    }
    else
    {
        pQuestData->nStatusFlags = 0;
        QUESTS_UnitIterate(pQuestData, 1, nullptr, sub_00000001405E2D40, true);
#line 795 "D2Game\\src\\Quests\\a1q4.cpp"
        QUESTS_StateDebug(pQuestData, 3, __FILE__, __LINE__);
        pQuestDataEx->nInifussTreeObjectMode = 0;
    }
}
