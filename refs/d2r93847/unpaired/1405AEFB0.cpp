// 0x00000001405AEFB0  D2Game\src\Ai\AiThink2.cpp
// Adapted from Iblis-Codex AITHINK_Fn065_FetishShaman (1.14d 0x005F9A80). D2R searches with the pet-aware finder
// (0x1405AC920) when 0x14034C260 says so, and fills the minion command with the target's type and id.
struct D2UnitStrc;
struct D2GameStrc;
struct D2SkillStrc;

struct D2SeedStrc
{
    unsigned int nLowSeed;
    unsigned int nHighSeed;
};

struct D2MonStatsTxt
{
    char _unk0x00[0x90];
    short wAiParam[8][3];                            // +0x90
    char _unk0xC0[0x104];
    short nSkills[8];                                 // +0x1C4
    unsigned char nSkillMode[8];                     // +0x1D4
};

struct D2AiTickParamStrc
{
    void* pAiControl;                                // +0x00
    char _unk0x08[0x8];
    D2UnitStrc* pTarget;                             // +0x10
    char _unk0x18[0x8];
    int nTargetDistance;                             // +0x20
    int bCombat;                                     // +0x24
    D2MonStatsTxt* pMonstatsTxt;                     // +0x28
    char _unk0x30[0x8];
    unsigned char nDifficulty;                       // +0x38
};

struct D2AiCmdStrc
{
    D2AiCmdStrc* pNext;                              // +0x00
    D2AiCmdStrc* pPrev;                              // +0x08
    int nCmdParam0;                                  // +0x10
    int nCmdParam1;                                  // +0x14
    int nCmdParam2;                                  // +0x18
    int nCmdParam3;                                  // +0x1C
    int nCmdParam4;                                  // +0x20
    int nUnk0x24;
    long long nUnk0x28;
};

struct AiTacticsTargetSearch
{
    D2UnitStrc* pTarget;                             // +0x00
    D2UnitStrc* pClosestAliveTarget;                 // +0x08
    char _unk0x10[0x8];
    int nDistance;                                   // +0x18
    int nSquaredDistanceToClosestAliveTarget;        // +0x1C
    int nMaxSearchRangeSquared;                      // +0x20
    char _unk0x24[0x4];
    int nHealCapability;                             // +0x28
    char _unk0x2C[0x8];
    int nAliveTargets;                               // +0x34
    char _unk0x38[0x70 - 0x38];
};

typedef int (*AITARGETTEST)(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, AiTacticsTargetSearch* pArg);

D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit);   // 0x000000014034A1E0
D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID);   // 0x000000014033DCD0
int sub_000000014033D1E0_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nValue, int nUnused);   // 0x000000014033D1E0
// iblis: differs the call sets r8d with lea r8d,[r9+1] (a 32-bit argument); unsigned char gives mov r8b,1
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char*, int);   // 0x000000014034A330
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
void sub_00000001404A48A0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiCmdStrc* pAiCmd);   // 0x00000001404A48A0
int sub_00000001404A7BC0(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkillId, D2UnitStrc* pTarget, int nX, int nY, unsigned char bQueue);   // 0x00000001404A7BC0
bool sub_000000014034C260(D2UnitStrc* pUnit);   // 0x000000014034C260
void sub_00000001405AC920(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam, AiTacticsTargetSearch* pArg, AITARGETTEST pfTest, int nMode);   // 0x00000001405AC920
void sub_0000000140596340(D2GameStrc* pGame, D2UnitStrc* pUnit, AiTacticsTargetSearch* pArg, AITARGETTEST pfTest, int nMode);   // 0x0000000140596340
int sub_00000001405BA8E0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, AiTacticsTargetSearch* pArg);   // 0x00000001405BA8E0
int sub_00000001405A7510(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, D2UnitStrc* pTarget, int nX, int nY);   // 0x00000001405A7510
void sub_00000001404A8090(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nSteps, unsigned short nFlags);   // 0x00000001404A8090
int sub_00000001404A7CF0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, D2UnitStrc* pTarget, int nX, int nY);   // 0x00000001404A7CF0
int sub_00000001404A7F70(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nFlag, int bSteps);   // 0x00000001404A7F70
void AITACTICS_Idle(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames);   // 0x00000001404A6D10

static __forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long nValue = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nValue);
    pSeed->nHighSeed = static_cast<unsigned int>(nValue >> 32);
    return static_cast<unsigned int>(nValue);
}

#define AI_PARAM(nParamId) (pMonStatsTxt->wAiParam[nParamId][nDifficulty])

// 0x00000001405AEFB0
void sub_00000001405AEFB0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    const int nDistance = pAiTickParam->nTargetDistance;
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    D2SeedStrc* pSeed = UNITS_GetSeed(pUnit);
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    const unsigned char nDifficulty = pAiTickParam->nDifficulty;
    int nSkillLevel;
    D2SkillStrc* pSkill;
    AiTacticsTargetSearch arg;
    D2AiCmdStrc aiCmd;

    if (pMonStatsTxt->nSkills[0] < 0
        || !(pSkill = SKILLS_GetSkillById(pUnit, pMonStatsTxt->nSkills[0], -1))
        || (nSkillLevel = sub_000000014033D1E0_GetSkillLevel(pUnit, pSkill, 1, 0)) <= 0)
    {
        nSkillLevel = 1;
    }

    if (pMonStatsTxt->nSkills[0] >= 0 && nDistance < nSkillLevel && !STATES_CheckState(pUnit, 12))
    {
        aiCmd.nCmdParam0 = 1;
#line 6763 "D2Game\\src\\Ai\\AiThink2.cpp"
        aiCmd.nCmdParam2 = UNITS_GetUnitId(pTarget, __FILE__, __LINE__);
        aiCmd.nCmdParam1 = UNITS_GetUnitType(pTarget);
        sub_00000001404A48A0(pGame, pUnit, &aiCmd);
        sub_00000001404A7BC0(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkills[0], pTarget, 0, 0, 0);
        return;
    }

    if (STATES_CheckState(pUnit, 12))
    {
        STATES_ToggleState(pUnit, 12, 0);
    }

    arg.pTarget = nullptr;
    arg.pClosestAliveTarget = nullptr;
    arg.nDistance = 0x7FFFFFFF;
    arg.nSquaredDistanceToClosestAliveTarget = 0x7FFFFFFF;
    arg.nMaxSearchRangeSquared = AI_PARAM(4) * AI_PARAM(4);
    arg.nHealCapability = AI_PARAM(1);
    arg.nAliveTargets = 0;
    if (sub_000000014034C260(pUnit))
    {
        if (!arg.nHealCapability)
        {
            arg.nHealCapability = 1;
        }

        sub_00000001405AC920(pGame, pUnit, pAiTickParam, &arg, sub_00000001405BA8E0, 1);
    }
    else
    {
        sub_0000000140596340(pGame, pUnit, &arg, sub_00000001405BA8E0, 1);
    }

    D2UnitStrc* pDeadTarget = arg.pTarget;
    if (pDeadTarget && static_cast<int>(SEED_RollRandomNumber(pSeed) % 100) < AI_PARAM(0)
        && sub_00000001405A7510(pGame, pUnit, pMonStatsTxt->nSkills[2], pDeadTarget, 0, 0))
    {
        aiCmd.nCmdParam0 = 10;
#line 6811 "D2Game\\src\\Ai\\AiThink2.cpp"
        aiCmd.nCmdParam2 = UNITS_GetUnitId(pDeadTarget, __FILE__, __LINE__);
        aiCmd.nCmdParam1 = 1;
        sub_00000001404A48A0(pGame, pUnit, &aiCmd);

        if (arg.nDistance > AI_PARAM(2))
        {
            sub_00000001404A8090(pGame, pUnit, pDeadTarget, 10, 0);
        }
        else
        {
            sub_00000001404A7CF0(pGame, pUnit, pMonStatsTxt->nSkills[2], pDeadTarget, 0, 0);
        }
        return;
    }

    if (static_cast<int>(SEED_RollRandomNumber(pSeed) % 100) < AI_PARAM(3))
    {
        sub_00000001404A7F70(pGame, pUnit, pTarget, 4, 0);
    }
    else
    {
        AITACTICS_Idle(pGame, pUnit, 10);
    }
}
