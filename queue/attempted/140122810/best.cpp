#include "D2Assert.h"

// Client missiles: creates a missile on every sub-tile of a disc around (nX, nY) that lies in a room, with an optional
// one-in-nChance roll per tile (D2Client/UNIT).

struct D2ActiveRoomStrc;
struct D2UnitStrc;
struct Unit;
struct Unit_14006EC60;

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2DynamicPathStrc
{
    char _unk0x00[0x20];
    D2ActiveRoomStrc* pRoom;                // 0x20
};

struct D2StaticPathStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x00
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char _unk0x08[0x28 - 0x08];
    D2SeedStrc tSeed;                       // 0x28
    char _unk0x30[0x38 - 0x30];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
    char _unk0x40[0x1BD - 0x40];
    unsigned char nDataSet;                 // 0x1BD
};

struct Record_1400DD730
{
    char _unk0x00[0x1A4];
    int nRandomFrames;                      // 0x1A4
};

struct D2MissileStrc
{
    unsigned int dwFlags;                   // 0x00
    char _unk0x04[0x4];
    D2UnitStrc* pOwner;                     // 0x08
    D2UnitStrc* pOrigin;                    // 0x10
    char _unk0x18[0x8];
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
    char _unk0x48[0x8];
    int nRandomFrame;                       // 0x50
    int nActivateFrame;                     // 0x54
    char _unk0x58[0x10];
    int castId;                             // 0x68
    char _unk0x6C[0x4];
    int nInitFunc;                          // 0x70
    int nInitArg;                           // 0x74
    char _unk0x78[0x20];
};

Unit* sub_000000014006EC60(Unit_14006EC60* pUnit);   // 0x000000014006EC60
Record_1400DD730* sub_00000001400DD730(unsigned char nVersion, int nId);   // 0x00000001400DD730
void* sub_00000001401316E0(D2MissileStrc* pMissile, int nValue);   // 0x00000001401316E0
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}

inline int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    auto v5_r = nMax; auto& v5_ = v5_r;
    if (v5_ <= 0)
        return 0;
    if ((v5_ - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % static_cast<unsigned int>(nMax);
    { auto r_ = SEED_RollRandomNumber(pSeed) & (nMax - 1); return r_; }
}

inline D2ActiveRoomStrc* PATH_GetRoom(D2DynamicPathStrc* pPath)
{
    return pPath->pRoom;
}

inline D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);

    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->pRoom;
    default:
        if (pUnit->pDynamicPath)
        {
            return PATH_GetRoom(pUnit->pDynamicPath);
        }
        return 0;
    }
}

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
    {
        return 6;
    }
    return pUnit->dwUnitType;
}

inline D2UnitStrc* GetOwner(D2UnitStrc* pUnit)
{
    if (UNITS_GetUnitType(pUnit) == 0 || UNITS_GetUnitType(pUnit) == 1)
    {
        return pUnit;
    }
    return (D2UnitStrc*)sub_000000014006EC60((Unit_14006EC60*)pUnit);
}

inline unsigned char UNITS_GetDataSet(D2UnitStrc* pUnit)
{
    if (!pUnit)
    {
        return 0;
    }
    return pUnit->nDataSet;
}

// 0x0000000140122810
void sub_0000000140122810(D2UnitStrc* pUnit, int nX, int nY, int nRadius, int nMissile, int nSkill, int nSkillLevel, int nCastId, int nChance, int nStep)
{ int l_nMissile = nMissile; int k_nMissile = l_nMissile;
    Record_1400DD730*& pRecord = *(Record_1400DD730**)&l_nMissile; pRecord = sub_00000001400DD730(UNITS_GetDataSet(pUnit), k_nMissile);
    D2UnitStrc* pOwner = GetOwner(pUnit);
    if (!pOwner)
    {
        return;
    }

    D2MissileStrc tMissile = {};
    tMissile.dwFlags = 0x201;
    tMissile.pOwner = pOwner;
    tMissile.nMissile = k_nMissile;
    tMissile.nSkill = nSkill;
    tMissile.nSkillLevel = nSkillLevel;
    tMissile.castId = nCastId;

    int nCount = 0;
    int c_nRadiusSq = nRadius * nRadius; int nRadiusSq = c_nRadiusSq;
    for (int nOffsetY = -nRadius; nOffsetY <= nRadius; nOffsetY += nStep)
    {
        const int nDistY = nOffsetY * nOffsetY;
        for (int nOffsetX = -nRadius; nOffsetX <= nRadius; nOffsetX += nStep)
        {
            if (nOffsetX * nOffsetX + nDistY > nRadiusSq)
            {
                continue;
            }

            D2_ASSERT(pUnit);
            if (SEED_RollLimitedRandomNumber(&pUnit->tSeed, nChance))
            {
                continue;
            }

            tMissile.nX = nX + nOffsetX;
            tMissile.nY = nY + nOffsetY;
            if (pRecord->nRandomFrames)
            {
                tMissile.nRandomFrame = SEED_RollLimitedRandomNumber(&pUnit->tSeed, pRecord->nRandomFrames);
            }

            if (COLLISION_GetRoomBySubTileCoordinates(UNITS_GetRoom(pUnit), tMissile.nX, tMissile.nY))
            {
                sub_00000001401316E0(&tMissile, nCount);
                ++nCount;
            }
        }
    }
}
