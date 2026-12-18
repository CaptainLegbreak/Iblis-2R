// 0x000000014045FB50  Source/D2Game/Missiles/MissMode.cpp
// Server missile hit function 29 (Iblis-Codex MISSMODE_SrvHit29_FrozenOrb): when the orb runs out of frames it
// bursts into a ring of its first hit sub-missile. Adapted from Iblis-Codex; D2R passes the cast id.
#include "D2Assert.h"

struct D2DynamicPathStrc;

struct D2StaticPathStrc
{
    unsigned char pad0000[0x10];
    int nX;                                            // +0x10
    int nY;                                            // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                           // +0x00
    unsigned char pad0004[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;               // +0x38
        D2StaticPathStrc* pStaticPath;                 // +0x38
    };
};

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2MissilesTxt
{
    char _unk0x00[0x3A];
    short wSubMissile[3];                            // +0x3A
    char _unk0x40[0x6];
    short wHitSubMissile[4];                         // +0x46
    char _unk0x4E[0x22];
    int n70;                                         // +0x70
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
    unsigned char pad006c[0xC];
    int nUnk78;                                        // +0x78
    unsigned char pad007c[0x10];
    bool bUnk8C;                               // +0x8C
    int nUnk90;                                    // +0x90
};

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char*, int);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040
D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int sub_00000001403BC450(D2UnitStrc* pMissile);   // 0x00000001403BC450
int sub_00000001403BB470(D2UnitStrc* pMissile);   // 0x00000001403BB470
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
D2UnitStrc* sub_00000001405371A0(D2GameStrc*, D2MissileStrc*); // 0x00000001405371A0
int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30

int MISSILE_GetFramesLeft(const D2UnitStrc* pMissile);   // 0x00000001403BB1E0
void sub_00000001403BD8A0(D2UnitStrc* pMissile, int nStep);   // 0x00000001403BD8A0
void sub_00000001403BDA20(D2UnitStrc* pMissile, int nValue);   // 0x00000001403BDA20

// 0x000000014045FB50
int MISSMODE_SrvHit29_FrozenOrb(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit)
{
#line 4944 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord || pMissilesTxtRecord->wHitSubMissile[0] < 0)
    {
        return 1;
    }

    if (MISSILE_GetFramesLeft(pMissile))
    {
        return 2;
    }

    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pOwner)
    {
        return 1;
    }

    D2MissileStrc missileParams = {};
    missileParams.dwFlags = 2;
    missileParams.pOwner = pOwner;
    missileParams.pOrigin = pMissile;
    missileParams.nSkill = sub_00000001403BC450(pMissile);
    missileParams.nSkillLevel = sub_00000001403BB470(pMissile);
    missileParams.nCastId = GetUnitCastId(pMissile);
    missileParams.nMissile = pMissilesTxtRecord->wHitSubMissile[0];

    int nParam = pMissilesTxtRecord->n70;
    if (nParam < 1)
    {
        nParam = 1;
    }

    static const int xOffsets[64] =
    {
        30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2, 0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29,
        -30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2, 0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29
    };

    static const int yOffsets[64] =
    {
        0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29, 30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2,
        0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29, -30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2
    };

    for (long long i = 0; i < 64; i += static_cast<unsigned int>(nParam))
    {
        missileParams.nTargetX = xOffsets[i];
        missileParams.nTargetY = yOffsets[i];
        D2UnitStrc* pHitSubMissile = sub_00000001405371A0(pGame, &missileParams);
        if (pHitSubMissile)
        {
            sub_00000001403BD8A0(pHitSubMissile, xOffsets[i]);
            sub_00000001403BDA20(pHitSubMissile, yOffsets[i]);
        }
    }

    return 3;
}
