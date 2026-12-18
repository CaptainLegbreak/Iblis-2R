// 0x00000001405C99B0  Source/D2Game/Ai/AiThink4.cpp
// Adapted from Iblis-Codex AITHINK_Fn108_Fenris (1.14d 0x005ED2A0, Source/D2Game/Ai/AiThink4.cpp): the Druid's
// Dire Wolf. Without an owner it leaps at the remembered player (skill 2) or idles; with one it remembers the owner,
// follows it in town, otherwise picks its own or its owner's target, leaps back to a far owner, follows a running
// owner, eats corpses (skill 1, unless in Fenris rage) and attacks or runs to its target. D2R reads the difficulty
// from the tick parameters and inlines the client coordinate reads.
struct D2ActiveRoomStrc;
struct D2DynamicPathStrc;

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                         // +0x00
    char _unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        D2StaticPathStrc* pStaticPath;               // +0x38
    };
};

struct D2GameStrc
{
    char _unk0x000[0x170];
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
    char _unk0x00[0x68];
    short nVelocity;                                 // +0x68
    short nRun;                                      // +0x6A
    char _unk0x6C[0x24];
    short wAiParam[8][3];                            // +0x90
    char _unk0xC0[0x104];
    short nSkills[8];                                // +0x1C4
    unsigned char nSkillMode[8];                     // +0x1D4
};

struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;                     // +0x00
    char _unk0x08[0x20];
    D2MonStatsTxt* pMonstatsTxt;                     // +0x28
    char _unk0x30[0x8];
    unsigned char nDifficulty;                       // +0x38
};

int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
int sub_00000001402F0750(D2ActiveRoomStrc* pRoom);   // 0x00000001402F0750
int DRLG_UnitEdgeDistance(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x0000000140324FC0
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
int sub_0000000140348650(D2UnitStrc*, D2UnitStrc*, int, int);   // 0x0000000140348650
D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit);   // 0x000000014034A1E0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* ptGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
D2UnitStrc* AIGENERAL_GetAiOwner(D2UnitStrc* pUnit);   // 0x00000001404A53C0
void* AITACTICS_FindTargetWithinRange(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pTargetArgs, int* pDistance, void* pSearchArgs, int nRange, unsigned char nFlags);   // 0x00000001404A6720
void AITACTICS_Idle(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames);   // 0x00000001404A6D10
void sub_00000001404A6E50(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames);   // 0x00000001404A6E50
void sub_00000001404A7270_SetVelocity(D2UnitStrc* pUnit, int nPathType, int nVelocityBonus, unsigned char nDistance);   // 0x00000001404A7270
int sub_00000001404A74A0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x00000001404A74A0
void sub_00000001404A78E0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, D2UnitStrc* pTarget);   // 0x00000001404A78E0
int sub_00000001404A7BC0(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char bMode, int nSkillId, D2UnitStrc* pTarget, int nX, int nY, unsigned char nFlag);   // 0x00000001404A7BC0
void sub_00000001404A8320(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nSteps);   // 0x00000001404A8320
D2UnitStrc* sub_0000000140584CE0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pOwner, int nRange);   // 0x0000000140584CE0
void* sub_0000000140595750(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg3, void* pArg4, void* pArg5, unsigned char nArg6);   // 0x0000000140595750
int sub_0000000140597490(D2UnitStrc*, D2UnitStrc*);   // 0x0000000140597490
void sub_00000001405BC940(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pUnit, int nArg4, int nArg5, int nArg6, unsigned char nArg7);   // 0x00000001405BC940
int sub_00000001405BD1E0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2UnitStrc* pOwner, int bCombat, D2AiTickParamStrc* pAiTickParam, int nArg1, int nArg2);   // 0x00000001405BD1E0

static __forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return (unsigned int)lSeed;
}

static __forceinline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
    }
}

static __forceinline int CLIENTS_GetUnitY(D2UnitStrc* pUnit)
{
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
    }
}

// 0x00000001405C99B0
void AITHINK_Fn108_Fenris(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    const unsigned char nDifficulty = pAiTickParam->nDifficulty;
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    D2MonStatsTxt* pMonStatsTxtRecord = pAiTickParam->pMonstatsTxt;
    D2UnitStrc* pOwner = AIGENERAL_GetAiOwner(pUnit);
    if (!pOwner)
    {
        if (pAiControl->dwAiParam[2])
        {
            D2UnitStrc* pPlayer = SUNIT_GetServerUnit(pGame, 0, pAiControl->dwAiParam[2]);
            if (pMonStatsTxtRecord->nSkills[1] >= 0 && pPlayer)
            {
                sub_00000001404A7BC0(pGame, pUnit, pMonStatsTxtRecord->nSkillMode[1], pMonStatsTxtRecord->nSkills[1], nullptr, CLIENTS_GetUnitX(pPlayer), CLIENTS_GetUnitY(pPlayer), 0);
                EVENT_SetEvent(pGame, pUnit, 0, pGame->dwGameFrame + 6, 0, 0, 0);
                sub_00000001404A6E50(pGame, pUnit, 8);
                return;
            }
        }

        AITACTICS_Idle(pGame, pUnit, 10);
        return;
    }

#line 4801 "D2Game\\src\\Ai\\AiThink4.cpp"
    pAiControl->dwAiParam[2] = UNITS_GetUnitId(pOwner, __FILE__, __LINE__);

    if (sub_00000001402F0750(UNITS_GetRoom(pUnit)))
    {
        if (!sub_00000001405BD1E0(pGame, pUnit, nullptr, pOwner, 0, pAiTickParam, 0, 6))
        {
            AITACTICS_Idle(pGame, pUnit, 33);
        }
        return;
    }

    int nDistance;
    int bCombat;
    int nOwnerTargetDistance;
    int bOwnerTargetCombat;
    const int nMaxDistance = pMonStatsTxtRecord->wAiParam[3][nDifficulty];
    D2UnitStrc* pTarget = static_cast<D2UnitStrc*>(AITACTICS_FindTargetWithinRange(pGame, pUnit, pAiControl, &nDistance, &bCombat, nMaxDistance, nDifficulty));
    D2UnitStrc* pOwnerTarget = static_cast<D2UnitStrc*>(sub_0000000140595750(pGame, pOwner, pAiControl, &nOwnerTargetDistance, &bOwnerTargetCombat, nDifficulty));

    if (pTarget && !sub_0000000140597490(pUnit, pTarget))
    {
        pTarget = nullptr;
    }

    if (!pTarget && pOwnerTarget && nOwnerTargetDistance < nMaxDistance && sub_0000000140597490(pUnit, pOwnerTarget))
    {
        pTarget = pOwnerTarget;
        nDistance = nOwnerTargetDistance;
    }

    const int nOwnerDistance = DRLG_UnitEdgeDistance(pOwner, pUnit);
    if (pTarget && nOwnerDistance > nMaxDistance && DRLG_UnitEdgeDistance(pOwner, pTarget) > nMaxDistance)
    {
        pTarget = nullptr;
    }

    int nVelocityBonus = 100;
    if (pMonStatsTxtRecord->nVelocity > 0)
    {
        nVelocityBonus = 100 * pMonStatsTxtRecord->nRun / pMonStatsTxtRecord->nVelocity - 100;
    }
    nVelocityBonus = nVelocityBonus < 100 ? nVelocityBonus : 100;

    if (pMonStatsTxtRecord->nSkills[1] >= 0 && nOwnerDistance > 50)
    {
        sub_00000001404A7BC0(pGame, pUnit, pMonStatsTxtRecord->nSkillMode[1], pMonStatsTxtRecord->nSkills[1], nullptr, CLIENTS_GetUnitX(pOwner), CLIENTS_GetUnitY(pOwner), 0);
        EVENT_SetEvent(pGame, pUnit, 0, pGame->dwGameFrame + 2, 0, 0, 0);
        sub_00000001404A6E50(pGame, pUnit, 10);
        return;
    }

    if (nOwnerDistance > pMonStatsTxtRecord->wAiParam[4][nDifficulty])
    {
        sub_00000001405BC940(pGame, pOwner, pUnit, 0, 1, 100, 0);
        return;
    }

    const unsigned int nAnimMode = UNITS_GetUnitMode(pOwner);
    if (nOwnerDistance > nMaxDistance)
    {
        if (nAnimMode == 3)
        {
            sub_00000001405BC940(pGame, pOwner, pUnit, 0, 1, 100, 0);
            return;
        }

        if (nAnimMode == 2 || nAnimMode == 6)
        {
            sub_00000001405BC940(pGame, pOwner, pUnit, 0, 0, 0, 0);
            return;
        }
    }

    if (sub_00000001405BD1E0(pGame, pUnit, pTarget, pOwner, bCombat, pAiTickParam, 1, 6))
    {
        return;
    }

    const int bState = STATES_CheckState(pUnit, 138);
    if (pMonStatsTxtRecord->nSkills[0] >= 0 && !bState
        && ((int)(SEED_RollRandomNumber(UNITS_GetSeed(pUnit)) % 100) < pMonStatsTxtRecord->wAiParam[2][nDifficulty] || !pTarget || pAiTickParam->pAiControl->dwAiParam[0]))
    {
        D2UnitStrc* pCorpse = sub_0000000140584CE0(pGame, pUnit, pOwner, 10);
        if (pCorpse && DRLG_UnitEdgeDistance(pCorpse, pUnit) < nMaxDistance / 2)
        {
            if (sub_0000000140348650(pUnit, pCorpse, 0, 0))
            {
                pAiTickParam->pAiControl->dwAiParam[0] = 0;
                sub_00000001404A7BC0(pGame, pUnit, pMonStatsTxtRecord->nSkillMode[0], pMonStatsTxtRecord->nSkills[0], pCorpse, 0, 0, 0);
                return;
            }

            if (!bCombat)
            {
                sub_00000001404A74A0(pGame, pUnit, pCorpse);
                pAiTickParam->pAiControl->dwAiParam[0] = 1;
#line 4918 "D2Game\\src\\Ai\\AiThink4.cpp"
                pAiTickParam->pAiControl->dwAiParam[1] = UNITS_GetUnitId(pCorpse, __FILE__, __LINE__);
                return;
            }
        }
    }
    else
    {
        pAiTickParam->pAiControl->dwAiParam[0] = 0;
    }

    if (bCombat)
    {
        sub_00000001404A78E0(pGame, pUnit, 4, pTarget);
        sub_00000001404A6E50(pGame, pUnit, pMonStatsTxtRecord->wAiParam[0][nDifficulty]);
        return;
    }

    if (pTarget)
    {
        sub_00000001404A7270_SetVelocity(pUnit, 0, nVelocityBonus, 0);
        sub_00000001404A74A0(pGame, pUnit, pTarget);
        return;
    }

    if ((int)(SEED_RollRandomNumber(UNITS_GetSeed(pUnit)) % 100) < pMonStatsTxtRecord->wAiParam[1][nDifficulty])
    {
        sub_00000001404A8320(pGame, pUnit, 10);
        return;
    }

    AITACTICS_Idle(pGame, pUnit, 15);
}
