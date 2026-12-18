// 0x00000001405CEEA0  Source/D2Game/Ai/AiThink4.cpp
// Adapted from Iblis-Codex AITHINK_Fn105_ShadowWarrior (1.14d 0x005EAFA0). The shadow warrior copies its owner's
// left and right skills, picks one at random (or a plain attack in melee), and waits the skill's delay / 3 frames.
// D2R reads the difficulty from the tick parameters instead of the game.

struct D2UnitStrc;
struct D2SkillStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

struct D2SeedStrc
{
    unsigned int nLowSeed;                           // +0x00
    unsigned int nHighSeed;                          // +0x04
};

struct D2AiControlStrc
{
    char _unk0x00[0x44];
    int dwAiParam[3];                                // +0x44
};

struct D2MonStatsTxt
{
    char _unk0x00[0x90];
    short wAiParam[8][3];                            // +0x90
};

struct D2SkillsTxt
{
    char _unk0x000[0x234];
    unsigned int dwDelay;                            // +0x234
};

struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;                     // +0x00
    char _unk0x08[0x8];
    D2UnitStrc* pTarget;                             // +0x10
    char _unk0x18[0x8];
    int nTargetDistance;                             // +0x20
    int bCombat;                                     // +0x24
    D2MonStatsTxt* pMonstatsTxt;                     // +0x28
    char _unk0x30[0x8];
    unsigned char nDifficulty;                       // +0x38
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x0000000140097790
int DRLG_UnitEdgeDistance(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x0000000140324FC0
int sub_000000014033D1E0_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nValue, int nUnused);   // 0x000000014033D1E0
// iblis: differs the third argument is passed as a full int here (mov r8d, esi holding 1)
int SKILLS_GetSkillMode(D2SkillStrc* pSkill);   // 0x000000014033D900
D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, int nSkillId, unsigned int nOwnerGUID);   // 0x000000014033DCD0
// iblis: differs the -1 owner is loaded as mov r8d, 0xFFFFFFFF (an unsigned value), not lea from a known register
int sub_000000014033E080(D2SkillStrc* pSkill, const char* szFile, int nLine);   // 0x000000014033E080
// iblis: differs this caller passes the file and line (rdx, r8d) of the 1.14d getter; the verified body does not read them
void sub_000000014033EFB0(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nArg, const char* szFile, int nLine);   // 0x000000014033EFB0
int sub_000000014033F790(D2UnitStrc* pUnit, D2SkillStrc* pSkill);   // 0x000000014033F790
D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit);   // 0x000000014034A1E0
D2SkillStrc* UNITS_GetLeftSkill(D2UnitStrc* hUnit);   // 0x000000014034A540
D2SkillStrc* UNITS_GetRightSkill(D2UnitStrc* hUnit);   // 0x000000014034B400
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nArg);   // 0x000000014048B890
D2UnitStrc* AIGENERAL_GetAiOwner(D2UnitStrc* pUnit);   // 0x00000001404A53C0
void AITACTICS_Idle(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames);   // 0x00000001404A6D10
int sub_00000001404A74A0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x00000001404A74A0
int sub_00000001404A7BC0(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char bMode, int nSkillId, D2UnitStrc* pTarget, int nX, int nY, unsigned char nFlag);   // 0x00000001404A7BC0
int sub_00000001405BD1E0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2UnitStrc* pOwner, int bCombat, D2AiTickParamStrc* pAiTickParam, int nArg1, int nArg2);   // 0x00000001405BD1E0
int sub_00000001405C5EF0(D2UnitStrc* pUnit, D2UnitStrc* pOwner, D2SkillStrc* pSkill, D2AiTickParamStrc* pAiTickParam);   // 0x00000001405C5EF0
int sub_00000001405CF420(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pOwner, D2SkillStrc* pSkill, int nSkillId, int bCombat, D2AiTickParamStrc* pAiTickParam);   // 0x00000001405CF420

static __forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return (unsigned int)lSeed;
}

static __forceinline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % nMax;
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

#define D2_MIN(a, b) ((a) < (b) ? (a) : (b))
#define D2_MAX(a, b) ((a) > (b) ? (a) : (b))

// 0x00000001405CEEA0
void sub_00000001405CEEA0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    const unsigned char nDifficulty = pAiTickParam->nDifficulty;
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    const int bCombat = pAiTickParam->bCombat;
    const int nDistance = pAiTickParam->nTargetDistance;

    EVENT_DeleteEvent(pGame, pUnit, 2, 0);

    D2UnitStrc* pOwner = AIGENERAL_GetAiOwner(pUnit);
    if (!pOwner)
    {
        AITACTICS_Idle(pGame, pUnit, 100);
        return;
    }

    const int nLimit = D2_MIN(D2_MAX(pAiTickParam->pMonstatsTxt->wAiParam[7][2], 1), 256);
    pAiTickParam->pAiControl->dwAiParam[1] -= pMonStatsTxt->wAiParam[3][nDifficulty] + 1;
    if (pAiTickParam->pAiControl->dwAiParam[1] < 0 || pAiTickParam->pAiControl->dwAiParam[1] > 64 * nLimit)
    {
        pAiTickParam->pAiControl->dwAiParam[1] = 0;
    }

    const int nOwnerDistance = DRLG_UnitEdgeDistance(pUnit, pOwner);
    if (nDistance > pMonStatsTxt->wAiParam[0][nDifficulty] || nOwnerDistance > pMonStatsTxt->wAiParam[1][nDifficulty])
    {
        pTarget = nullptr;
    }

    if (sub_00000001405BD1E0(pGame, pUnit, pTarget, pOwner, bCombat, pAiTickParam, 0, 6))
    {
        return;
    }

    if (!pTarget)
    {
        goto idle;
    }

    {
    D2SkillStrc* pOwnerRight = UNITS_GetRightSkill(pOwner);
    D2SkillStrc* pOwnerLeft = UNITS_GetLeftSkill(pOwner);
    if (!pOwnerRight || !pOwnerLeft)
    {
        goto idle;
    }

#line 3031 "D2Game\\src\\Ai\\AiThink4.cpp"
    const int nRightId = sub_000000014033E080(pOwnerRight, __FILE__, __LINE__);
#line 3032 "D2Game\\src\\Ai\\AiThink4.cpp"
    const int nLeftId = sub_000000014033E080(pOwnerLeft, __FILE__, __LINE__);
    const int nRightLevel = sub_00000001405C5EF0(pUnit, pOwner, pOwnerRight, pAiTickParam);
    const int nLeftLevel = sub_00000001405C5EF0(pUnit, pOwner, pOwnerLeft, pAiTickParam);
#line 3037 "D2Game\\src\\Ai\\AiThink4.cpp"
    sub_000000014033EFB0(pUnit, nRightId, nRightLevel, 0, __FILE__, __LINE__);
#line 3038 "D2Game\\src\\Ai\\AiThink4.cpp"
    sub_000000014033EFB0(pUnit, nLeftId, nLeftLevel, 0, __FILE__, __LINE__);
    D2SkillStrc* pRight = SKILLS_GetSkillById(pUnit, nRightId, -1);
    D2SkillStrc* pLeft = SKILLS_GetSkillById(pUnit, nLeftId, -1);
    if (!pRight || !pLeft)
    {
        goto idle;
    }

    D2SkillStrc* pSelected = pRight;
    if (SEED_RollRandomNumber(UNITS_GetSeed(pUnit)) & 1)
    {
        pSelected = pLeft;
    }

#line 3050 "D2Game\\src\\Ai\\AiThink4.cpp"
    int nSkillId = sub_000000014033E080(pSelected, __FILE__, __LINE__);
    const int nCount = D2_MAX(pAiTickParam->pAiControl->dwAiParam[2], 1);
    int nChance = pMonStatsTxt->wAiParam[2][nDifficulty] - 2 * nCount;
    nChance = D2_MIN(D2_MAX(nChance, 5), 100);
    if (bCombat && (int)(SEED_RollRandomNumber(UNITS_GetSeed(pUnit)) % 100) < nChance)
    {
        pSelected = SKILLS_GetSkillById(pUnit, 0, -1);
        nSkillId = 0;
    }

    if (!sub_00000001405CF420(pGame, pUnit, pOwner, pSelected, nSkillId, bCombat, pAiTickParam))
    {
        pSelected = pSelected == pLeft ? pRight : pLeft;
#line 3069 "D2Game\\src\\Ai\\AiThink4.cpp"
        const int nAlternativeId = sub_000000014033E080(pSelected, __FILE__, __LINE__);
        if (!sub_00000001405CF420(pGame, pUnit, pOwner, pSelected, nAlternativeId, bCombat, pAiTickParam))
        {
            pSelected = SKILLS_GetSkillById(pUnit, 0, -1);
            if (!pSelected)
            {
#line 3077 "D2Game\\src\\Ai\\AiThink4.cpp"
                sub_000000014033EFB0(pUnit, 0, 1, 0, __FILE__, __LINE__);
                pSelected = SKILLS_GetSkillById(pUnit, 0, -1);
            }
        }
    }

    if (!pSelected)
    {
        goto idle;
    }

#line 3091 "D2Game\\src\\Ai\\AiThink4.cpp"
    nSkillId = sub_000000014033E080(pSelected, __FILE__, __LINE__);
    if (sub_000000014033F790(pUnit, pSelected) == 1)
    {
        if (bCombat)
        {
#line 3098 "D2Game\\src\\Ai\\AiThink4.cpp"
            const int nUseId = sub_000000014033E080(pSelected, __FILE__, __LINE__);
            const int nMode = SKILLS_GetSkillMode(pSelected);
            sub_00000001404A7BC0(pGame, pUnit, nMode, nUseId, pTarget, 0, 0, 0);
            const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
            int nLevel = sub_000000014033D1E0_GetSkillLevel(pUnit, pSelected, 1, 0);
            nLevel = nLevel > 1 ? nLevel : 1;
            const int nDelay = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwDelay, nSkillId, nLevel);
            pAiTickParam->pAiControl->dwAiParam[0] = nDelay / 3 + pGame->dwGameFrame + 18;
        }
        else
        {
            sub_00000001404A74A0(pGame, pUnit, pTarget);
            return;
        }
    }
    else
    {
#line 3114 "D2Game\\src\\Ai\\AiThink4.cpp"
        const int nUseId = sub_000000014033E080(pSelected, __FILE__, __LINE__);
        const int nMode = SKILLS_GetSkillMode(pSelected);
        sub_00000001404A7BC0(pGame, pUnit, nMode, nUseId, pTarget, 0, 0, 0);
        const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
        int nLevel = sub_000000014033D1E0_GetSkillLevel(pUnit, pSelected, 1, 0);
        nLevel = nLevel > 1 ? nLevel : 1;
        const int nDelay = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwDelay, nSkillId, nLevel);
        pAiTickParam->pAiControl->dwAiParam[0] = nDelay / 3 + pGame->dwGameFrame + 18;
    }
    return;
    }

idle:
    AITACTICS_Idle(pGame, pUnit, 25);
}
