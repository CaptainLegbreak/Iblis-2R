// 0x0000000140459380  Source/D2Game/Missiles/MissMode.cpp
// Server missile do function 15 (Iblis-Codex MISSMODE_SrvDo15_FrozenOrb): every few frames the orb releases its
// first sub-missile along the next of 64 directions. Adapted from Iblis-Codex; D2R asserts the direction index and
// passes the cast id.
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
    char _unk0x4E[0xE];
    int nSubMissileFrame[3];                         // +0x5C
    char _unk0x68[0x8];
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

int MISSILE_GetFramesElapsed(const D2UnitStrc* pMissile);   // 0x00000001403BB0F0
int sub_00000001403BC0A0(D2UnitStrc* pMissile);   // 0x00000001403BC0A0
void sub_00000001403BD8A0(D2UnitStrc* pMissile, int nStep);   // 0x00000001403BD8A0
int sub_0000000140463100(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x0000000140463100

extern const int gnSrvDo15_XPositions[64];   // 0x0000000141D1AEE0
extern const int gnSrvDo15_YPositions[64];   // 0x0000000141D1AFE0

// 0x0000000140459380
int MISSMODE_SrvDo15_FrozenOrb(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
#line 2015 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord || pMissilesTxtRecord->wSubMissile[0] < 0)
    {
        return 2;
    }

    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pOwner)
    {
        return 2;
    }

    const int nFrames = pMissilesTxtRecord->nSubMissileFrame[0] < 1 ? 1 : pMissilesTxtRecord->nSubMissileFrame[0];
    if (MISSILE_GetFramesElapsed(pMissile) % nFrames > 0)
    {
        return sub_0000000140463100(pGame, pMissile);
    }

    D2MissileStrc missileParams = {};
    missileParams.dwFlags = 2;
    missileParams.pOwner = pOwner;
    missileParams.pOrigin = pMissile;
    missileParams.nSkill = sub_00000001403BC450(pMissile);
    missileParams.nSkillLevel = sub_00000001403BB470(pMissile);
    missileParams.nCastId = GetUnitCastId(pMissile);
    missileParams.nMissile = pMissilesTxtRecord->wSubMissile[0];

    unsigned int nIndex = sub_00000001403BC0A0(pMissile);
#line 2042 "D2Game\\src\\Missiles\\MissMode.cpp"
    D2_ASSERT(nIndex < 64);
    nIndex %= 64;
    missileParams.nTargetX = gnSrvDo15_XPositions[nIndex];
    missileParams.nTargetY = gnSrvDo15_YPositions[nIndex];
    sub_00000001403BD8A0(pMissile, (nIndex + pMissilesTxtRecord->nSubMissileFrame[1]) % 64);
    sub_00000001405371A0(pGame, &missileParams);
    return sub_0000000140463100(pGame, pMissile);
}
