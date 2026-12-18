// 0x00000001404A37F0  Source/D2Game/Ai/AiThink.cpp
// Adapted from Iblis-Codex AITHINK_HandleMonsterAiPreActions and AITHINK_TryBossTauntOnSight (1.14d,
// Source/D2Game/Ai/AiThink.cpp) and D2MOO (MIT): what every monster AI tries first. A boss taunts a player it first
// sees, a teleporter may blink away, and a walker whose level has a special walk range picks a nearer target or
// wanders when the way to its target is blocked.
struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2AiControlStrc;
struct D2MonStatsTxt;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;                     // +0x00
    char _unk0x08[0x8];
    D2UnitStrc* pTarget;                             // +0x10
    char _unk0x18[0x8];
    int nTargetDistance;                             // +0x20
};

struct D2LevelsTxt
{
    char _unk0x00[0x37];
    unsigned char nMonSpcWalk;                       // +0x37
};

struct AiTacticsTargetSearch
{
    D2UnitStrc* pTarget;                             // +0x00
    char _unk0x08[0x10];
    int nDistance;                                   // +0x18
    char _unk0x1C[0xC];
    D2UnitStrc* pExcludedUnit;                       // +0x28
    char _unk0x30[0x40];
};

typedef int (*AITARGETTEST)(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, AiTacticsTargetSearch* pSearch);

bool sub_000000014038E870_CheckTypeFlag(D2UnitStrc* pUnit, unsigned short nFlag);   // 0x000000014038E870
int MONSTERS_GetBossFlag(const D2MonStatsTxt* pRecord, D2UnitStrc* pUnit);   // 0x00000001403AEFF0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
short sub_0000000140105470(unsigned char nDataSet, int nMonsterId);   // 0x0000000140105470
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int sub_0000000140597440(D2AiControlStrc* pAi, int nFlag);   // 0x0000000140597440
void SUNIT_AttachSound(D2UnitStrc* pUnit, unsigned short nSoundId, D2UnitStrc* pTarget);   // 0x0000000140491960
void sub_00000001405972A0(D2AiControlStrc* pAi, int nFlag, int bSet);   // 0x00000001405972A0
void AITACTICS_Idle(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames);   // 0x00000001404A6D10
int sub_00000001404A3350(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam);   // 0x00000001404A3350
int sub_000000014010AD70(unsigned char nDataSet, int nClassId, int nIndex);   // 0x000000014010AD70
int sub_00000001401A2D30(unsigned char nDataSet, int nClassId, int nKind);   // 0x00000001401A2D30
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
D2LevelsTxt* DATATBLS_GetLevelsTxtRecord(unsigned char nDataFlag, int nLevelId);   // 0x000000014032C4A0
int sub_0000000140597490(D2UnitStrc*, D2UnitStrc*);   // 0x0000000140597490
void sub_0000000140596340(D2GameStrc* pGame, D2UnitStrc* pUnit, AiTacticsTargetSearch* pSearch, AITARGETTEST pfTest, int nMode);   // 0x0000000140596340
void sub_00000001404A8320(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nSteps);   // 0x00000001404A8320

static __forceinline int AITHINK_TryBossTauntOnSight(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    const int bBoss = sub_000000014038E870_CheckTypeFlag(pUnit, 8) || MONSTERS_GetBossFlag(nullptr, pUnit);
#line 802 "D2Game\\src\\Ai\\AiThink.cpp"
    if (sub_0000000140105470(pGame->nDataSet, UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__)) == 250 || bBoss)
    {
        if (static_cast<unsigned int>(pAiTickParam->nTargetDistance) < 20 && UNITS_GetUnitType(pAiTickParam->pTarget) == 0 && !sub_0000000140597440(pAiTickParam->pAiControl, 0x10))
        {
            SUNIT_AttachSound(pUnit, 17, nullptr);
            sub_00000001405972A0(pAiTickParam->pAiControl, 0x10, 1);
            AITACTICS_Idle(pGame, pUnit, 20);
            return 1;
        }
    }

    return 0;
}

// 0x00000001404A37F0
int AITHINK_HandleMonsterAiPreActions(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    if (!pAiTickParam->pTarget)
    {
        return 0;
    }

    if (AITHINK_TryBossTauntOnSight(pGame, pUnit, pAiTickParam))
    {
        return 1;
    }

    if (sub_00000001404A3350(pGame, pUnit, pAiTickParam))
    {
        return 1;
    }

#line 913 "D2Game\\src\\Ai\\AiThink.cpp"
    const int nClassId = UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__);
    if (!sub_000000014010AD70(pGame->nDataSet, nClassId, 1))
    {
        return 0;
    }

#line 917 "D2Game\\src\\Ai\\AiThink.cpp"
    const int nModeClassId = UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__);
    if (!sub_00000001401A2D30(pGame->nDataSet, nModeClassId, 2))
    {
        return 0;
    }

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
    {
        return 0;
    }

    const unsigned int nMonSpcWalk = DATATBLS_GetLevelsTxtRecord(pGame->nDataSet, DUNGEON_GetLevelIdFromRoom(pRoom))->nMonSpcWalk;
    if (nMonSpcWalk == 0 || static_cast<unsigned int>(pAiTickParam->nTargetDistance) <= nMonSpcWalk)
    {
        return 0;
    }

    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    if (sub_0000000140597490(pUnit, pTarget))
    {
        return 0;
    }

    AiTacticsTargetSearch arg;
    arg.pTarget = nullptr;
    arg.nDistance = 0x7FFFFFFF;
    arg.pExcludedUnit = pTarget;
    sub_0000000140596340(pGame, pUnit, &arg, nullptr, 9);
    if (!arg.pTarget)
    {
        sub_00000001404A8320(pGame, pUnit, 4);
        return 1;
    }

    pAiTickParam->pTarget = arg.pTarget;
    pAiTickParam->nTargetDistance = arg.nDistance;
    return 0;
}
