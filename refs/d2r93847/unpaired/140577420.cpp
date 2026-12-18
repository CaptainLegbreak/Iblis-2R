// 0x0000000140577420  D2Game\src\Skills\SkillDruid.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo123_Volcano (1.14d 0x005C8080). D2R rolls the caster's seed inline and keeps
// the low byte, sets unit flag 0x40 through its setter, and queues the skill event through 0x1405396D0.
struct D2UnitStrc;
struct D2SkillsTxt;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SeedStrc
{
    unsigned int nLowSeed;
    unsigned int nHighSeed;
};

struct D2MissileStrc
{
    unsigned int dwFlags;
    D2UnitStrc* pOwner;
    D2UnitStrc* pOrigin;
    D2UnitStrc* pTarget;
    int nMissile;
    int nX;
    int nY;
    int nTargetX;
    int nTargetY;
    int nGfxArg;
    int nVelocity;
    int nSkill;
    int nSkillLevel;
    unsigned char pad0044[0x24];
    int nCastId;
    unsigned char pad006c[0x2c];
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int sub_0000000140571700(D2UnitStrc* pUnit, int nSkillId);   // 0x0000000140571700
int D2GAME_GetXAndYFromTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x0000000140432B70
int sub_0000000140434E90(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMissileId);   // 0x0000000140434E90
void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E790
D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit);   // 0x000000014034A1E0
D2UnitStrc* sub_00000001405371A0(D2GameStrc*, D2MissileStrc*);   // 0x00000001405371A0
void sub_00000001403BD8A0(D2UnitStrc* pMissile, int nStep);   // 0x00000001403BD8A0
void sub_00000001405396D0(D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned short nSkillId, short nArg4, int nArg5, int nArg6, unsigned char nArg7);   // 0x00000001405396D0
// iblis: differs the seventh argument carries the rolled byte (Volcano's random), not a flag

static __forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}

// 0x0000000140577420
int sub_0000000140577420(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    if (!SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId))
    {
        return 0;
    }

    const int nMissileId = sub_0000000140571700(pUnit, nSkillId);
    if (nMissileId <= 0)
    {
        return 0;
    }

    int nX;
    int nY;
    if (!D2GAME_GetXAndYFromTargetUnit(pGame, pUnit, &nX, &nY))
    {
        return 0;
    }

    if (!sub_0000000140434E90(pGame, pUnit, nMissileId))
    {
        return 0;
    }

    UNITS_SetUnitFlag40(pUnit, 1);

    const unsigned char nRand = (unsigned char)SEED_RollRandomNumber(UNITS_GetSeed(pUnit));

    D2MissileStrc missileParams = {};
    missileParams.dwFlags = 1;
    missileParams.pOwner = pUnit;
    missileParams.nX = nX;
    missileParams.nY = nY;
    missileParams.nSkill = nSkillId;
    missileParams.nSkillLevel = nSkillLevel;
    missileParams.nMissile = nMissileId;

    D2UnitStrc* pMissile = sub_00000001405371A0(pGame, &missileParams);
    if (!pMissile)
    {
        return 0;
    }

    sub_00000001403BD8A0(pMissile, nRand);
    sub_00000001405396D0(pUnit, nullptr, nSkillId, nSkillLevel, nX, nY, nRand);
    return 1;
}
