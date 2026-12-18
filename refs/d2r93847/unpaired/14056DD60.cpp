// 0x000000014056DD60  Source/D2Game/Skills/SkillAss.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo041_RoyalStrike_ProgressiveFn3 (1.14d, Source/D2Game/SKILLS/SkillAss.cpp)
// and D2MOO (MIT): the charge-up finisher's burst. Creates the progressive skill's missile count times at the
// target, each aimed at a random offset in [-20, 19] from a seed drawn off the caster.
struct D2UnitStrc;
struct D2SkillsTxt;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SeedStrc
{
    unsigned int nLowSeed;                           // +0x00
    unsigned int nHighSeed;                          // +0x04
};

struct D2MissileStrc
{
    unsigned int dwFlags;                            // +0x00
    D2UnitStrc* pOwner;                              // +0x08
    D2UnitStrc* pOrigin;                             // +0x10
    D2UnitStrc* pTarget;                             // +0x18
    int nMissile;                                    // +0x20
    int nX;                                          // +0x24
    int nY;                                          // +0x28
    int nTargetX;                                    // +0x2C
    int nTargetY;                                    // +0x30
    int nGfxArg;                                     // +0x34
    int nVelocity;                                   // +0x38
    int nSkill;                                      // +0x3C
    int nSkillLevel;                                 // +0x40
    unsigned char pad0044[0x24];
    int nCastId;                                     // +0x68
    unsigned char pad006c[0x2c];
};

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit);   // 0x000000014034A1E0
void sub_0000000140367110(D2SeedStrc* pSeed, int nSeed);   // 0x0000000140367110
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int D2GAME_GetXAndYFromTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x0000000140432B70
int sub_0000000140571700(D2UnitStrc* pUnit, int nSkillId);   // 0x0000000140571700
int sub_0000000140571590(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140571590
D2UnitStrc* sub_00000001405371A0(D2GameStrc*, D2MissileStrc*);   // 0x00000001405371A0
int PATH_GetPrecisionX(const D2SeedStrc* pSeed);   // 0x00000001402EF880
// iblis: differs 0x1402EF880 is a folded "read the first int" body; this caller reaches it as SEED_GetLowSeed(&tSeed)
void sub_00000001403BD8A0(D2UnitStrc* pMissile, int nStep);   // 0x00000001403BD8A0
void sub_00000001403BDA20(D2UnitStrc* pMissile, int nValue);   // 0x00000001403BDA20

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}

inline int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
    {
        return 0;
    }

    if ((nMax - 1) & nMax)
    {
        return SEED_RollRandomNumber(pSeed) % nMax;
    }

    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

// 0x000000014056DD60
int SKILLS_SrvDo041_RoyalStrike_ProgressiveFn3(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SeedStrc tSeed;
    sub_0000000140367110(&tSeed, SEED_RollRandomNumber(UNITS_GetSeed(pUnit)));
    if (!SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId))
    {
        return 0;
    }

    int nX;
    int nY;
    if (!D2GAME_GetXAndYFromTargetUnit(pGame, pUnit, &nX, &nY))
    {
        return 0;
    }

    const int nMissile = sub_0000000140571700(pUnit, nSkillId);
    if (nMissile <= 0)
    {
        return 0;
    }

    const int nCount = sub_0000000140571590(pGame, pUnit, nSkillId, nSkillLevel);
    if (!nCount)
    {
        return 0;
    }

    D2MissileStrc tMissileParams;
    memset(&tMissileParams, 0, sizeof(tMissileParams));
    tMissileParams.nX = nX;
    tMissileParams.dwFlags = 3;
    tMissileParams.nY = nY;
    tMissileParams.pOwner = pUnit;
    tMissileParams.nMissile = nMissile;
    tMissileParams.nSkill = nSkillId;
    tMissileParams.nSkillLevel = nSkillLevel;
    for (int i = 0; i < nCount; ++i)
    {
        tMissileParams.nTargetX = SEED_RollLimitedRandomNumber(&tSeed, 40) - 20;
        tMissileParams.nTargetY = SEED_RollLimitedRandomNumber(&tSeed, 40) - 20;
        if (!tMissileParams.nTargetX && !tMissileParams.nTargetY)
        {
            tMissileParams.nTargetX = 20;
        }

        D2UnitStrc* pMissile = sub_00000001405371A0(pGame, &tMissileParams);
        if (pMissile)
        {
            sub_00000001403BD8A0(pMissile, PATH_GetPrecisionX(&tSeed));
            sub_00000001403BDA20(pMissile, (static_cast<unsigned short>(tMissileParams.nTargetY) << 16) + static_cast<unsigned short>(tMissileParams.nTargetX));
        }
    }

    return 1;
}
