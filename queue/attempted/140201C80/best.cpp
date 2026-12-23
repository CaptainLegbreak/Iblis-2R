#include <cstring>

struct D2ActiveRoomStrc;
struct D2UnitStrc;

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2MissileStrc
{
    unsigned int dwFlags;                   // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    D2UnitStrc* pOrigin;                    // 0x10
    D2UnitStrc* pTarget;                    // 0x18
    int nMissile;                           // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int nTargetX;                           // 0x2C
    int nTargetY;                           // 0x30
    int nGfxArg;                            // 0x34
    int nVelocity;                          // 0x38
    int nSkill;                             // 0x3C
    int nSkillLevel;                        // 0x40
    int nLoops;                             // 0x44
    char _unk0x48[0x20];                    // 0x48
    int nCastId;                            // 0x68
    char _unk0x6C[0x04];                    // 0x6C
    int nInitFunc;                          // 0x70
    int nInitArg;                           // 0x74
    char _unk0x78[0x20];                    // 0x78
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
D2ActiveRoomStrc* sub_000000014029DA80(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80
void* sub_00000001401316E0(D2MissileStrc* pMissile, int nValue);   // 0x00000001401316E0

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline void SEED_InitLowSeed(D2SeedStrc* pSeed, unsigned int nLowSeed)
{
    pSeed->nLowSeed = nLowSeed;
    pSeed->nHighSeed = 666;
}

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return pSeed->nLowSeed;
}

inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
    {
        return 0;
    }
    if (((unsigned int)nMax - 1) & (unsigned int)nMax)
    {
        return (unsigned int)SEED_RollRandomNumber(pSeed) % (unsigned int)nMax;
    }
    return (unsigned int)SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

// Scatters missiles over a circle of nRadius around a point: as many tries as the radius squared, each from the seed.
// After Iblis-Codex's SKILLDESC_MissileScatter.
// 0x0000000140201C80
void SKILLDESC_MissileScatter(D2UnitStrc* pUnit, int nSeed, int nMissile, int nX, int nY, int nRadius, int nSkillId, int nSkillLevel)
{
    D2SeedStrc tSeed;
    SEED_InitLowSeed(&tSeed, nSeed);

    const int nRadiusSq = nRadius * nRadius;
    const int nRange = 2 * nRadius;

    D2MissileStrc tMissile;
    memset(&tMissile, 0, sizeof(tMissile));
    tMissile.dwFlags = 1;
    tMissile.pOwner = pUnit;
    tMissile.nSkill = nSkillId;
    tMissile.nSkillLevel = nSkillLevel;
    tMissile.nMissile = nMissile;

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    for (int i = 0; i < nRadiusSq; ++i)
    {
        const int nOffsetX = nRadius - SEED_RollLimitedRandomNumber(&tSeed, nRange);
        const int nOffsetY = nRadius - SEED_RollLimitedRandomNumber(&tSeed, nRange);
        if (nOffsetX * nOffsetX + nOffsetY * nOffsetY <= nRadiusSq)
        {
            tMissile.nX = nX + nOffsetX;
            tMissile.nY = nY + nOffsetY;
            if (sub_000000014029DA80(pRoom, tMissile.nX, tMissile.nY))
            {
                sub_00000001401316E0(&tMissile, 0);
            }
        }
    }
}
