struct D2GameStrc;
struct D2UnitStrc;
struct D2SeedStrc { unsigned int nLowSeed; unsigned int nHighSeed; };
struct D2AiThink11DataStrc { unsigned char padding[0x44]; int nMaxDistance; };
struct D2AiTickParamStrc
{
    D2AiThink11DataStrc* pAiData;
    unsigned char padding08[8];
    D2UnitStrc* pTarget;
    unsigned char padding18[8];
    int nTargetDistance;
};

D2SeedStrc* sub_000000014034A1E0(D2UnitStrc* pUnit); // 0x000000014034A1E0
void sub_00000001404A2690(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiThink11DataStrc* pAiData, int nUnused); // 0x00000001404A2690
void AITACTICS_Idle(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames); // 0x00000001404A6D10
void sub_00000001404A8090(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nSteps, unsigned short nFlags); // 0x00000001404A8090
void sub_00000001404A8320(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nSteps); // 0x00000001404A8320
int sub_0000000140597450(D2UnitStrc* pUnit); // 0x0000000140597450

static inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long nSeed = 0x6AC690C5ULL * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    return pSeed->nLowSeed;
}

static inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % nMax;
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

// 0x00000001404A3C70
void sub_00000001404A3C70_Think(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pTick)
{
    const int nDistance = pTick->nTargetDistance;
    D2UnitStrc* pTarget = pTick->pTarget;
    if (!sub_0000000140597450(pUnit) && nDistance >= 4)
    {
        D2AiThink11DataStrc* pAiData = pTick->pAiData;
        if (nDistance > 10 && pAiData->nMaxDistance == 0)
        {
            pAiData->nMaxDistance = 1;
            sub_00000001404A8090(pGame, pUnit, pTarget, 12, 0);
            return;
        }
        D2SeedStrc* pSeed = sub_000000014034A1E0(pUnit);
        if (SEED_RollLimitedRandomNumber(pSeed, 256) < 77)
        {
            sub_00000001404A8320(pGame, pUnit, 4);
            return;
        }
        if (SEED_RollLimitedRandomNumber(pSeed, 256) < 26)
            pAiData->nMaxDistance = 0;
    }
    else
        sub_00000001404A2690(pGame, pUnit, pTick->pAiData, 0);
    AITACTICS_Idle(pGame, pUnit, 10);
}
