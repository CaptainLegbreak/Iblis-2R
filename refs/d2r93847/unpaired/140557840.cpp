// Adapted from Iblis-Codex SKILLS_SrvDo008_MultipleShot_Teeth_ShockWave (1.14d, Source/D2Game/SKILLS/SkillAma.cpp)
// and D2MOO (MIT): dwCalc[0] missiles fanned out along the perpendicular of the shot, the dwCalc[2] middle ones
// active from the start and the outer ones from dwCalc[1]. D2R adds an init argument from the skill's fifth calc.
#include "D2Assert.h"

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
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x68];
    short wSrvMissileA;                              // +0x68
    short wSrvMissileB;                              // +0x6A
    char _unk0x6C[0x124];
    unsigned int dwCalc[3];                          // +0x190
    int nNextHitDelayCalc;                           // +0x19C
    int dwCalc1A0;                                   // +0x1A0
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
    int nLoops;                                      // +0x44
    int _unk0x48[3];
    int nActivateFrame;                              // +0x54
    int _unk0x58;
    int nRange;                                      // +0x5C
    int _unk0x60[4];
    int nInitFunc;                                   // +0x70
    int nInitArg;                                    // +0x74
    unsigned char pad0078[0x20];
};

int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int sub_00000001401B89A0_GetMissilesTxtCount(unsigned char nDataSet);   // 0x00000001401B89A0
void sub_00000001403376D0(int* pX, int* pY);   // 0x00000001403376D0
void sub_0000000140337750(int* pX, int* pY);   // 0x0000000140337750
int UNITS_GetWeaponClass(D2UnitStrc* pUnit);   // 0x000000014034B340
void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E790
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
int D2GAME_GetXAndYFromTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x0000000140432B70
D2UnitStrc* sub_00000001405371A0(D2GameStrc*, D2MissileStrc*);   // 0x00000001405371A0

inline int UNITS_GetClientX(const D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
    }
}

inline int UNITS_GetClientY(const D2UnitStrc* pUnit)
{
#line 1738 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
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

// 0x0000000140557840
int SKILLS_SrvDo008_MultipleShot_Teeth_ShockWave(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    UNITS_SetUnitFlag40(pUnit, 1);
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    int nX;
    int nY;
    if (!D2GAME_GetXAndYFromTargetUnit(pGame, pUnit, &nX, &nY))
    {
        return 1;
    }

    const int nTotal = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
    int nDx = nX - UNITS_GetClientX(pUnit);
    int nDy = nY - UNITS_GetClientY(pUnit);
    sub_00000001403376D0(&nDx, &nDy);
    sub_0000000140337750(&nDx, &nDy);
    nX += -(nDx * nTotal / 2);
    nY += -(nDy * nTotal / 2);

    int nMissile = pSkillsTxtRecord->wSrvMissileA;
    if (UNITS_GetWeaponClass(pUnit) != 1 && pSkillsTxtRecord->wSrvMissileB >= 0)
    {
        nMissile = pSkillsTxtRecord->wSrvMissileB;
    }

#line 636 "D2Game\\src\\Skills\\SkillAma.cpp"
    D2_ASSERT(nMissile >= 0 && nMissile < sub_00000001401B89A0_GetMissilesTxtCount(pGame->nDataSet));
    if (nMissile < 0 || nMissile >= sub_00000001401B89A0_GetMissilesTxtCount(pGame->nDataSet))
    {
        return 0;
    }

    int nActive = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[2], nSkillId, nSkillLevel);
    if (!nActive)
    {
        nActive = nTotal;
    }

    D2MissileStrc missile = {};
    missile.dwFlags = 0x820;
    missile.pOwner = pUnit;
    missile.pOrigin = pUnit;
    missile.nSkill = nSkillId;
    missile.nSkillLevel = nSkillLevel;
    missile.nMissile = nMissile;
    missile.nActivateFrame = sub_00000001403B5160(pGame->nDataSet, missile.pOwner, pSkillsTxtRecord->dwCalc[1], missile.nSkill, missile.nSkillLevel);
    missile.nInitArg = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc1A0, nSkillId, nSkillLevel);
    if (missile.nInitArg)
    {
        missile.nInitFunc = 4;
    }

    missile.dwFlags |= 0x20000;
    const int nOutside = (nTotal - nActive) / 2;
    for (int i = 0; i < nOutside; ++i)
    {
        missile.nTargetX = nX;
        missile.nTargetY = nY;
        sub_00000001405371A0(pGame, &missile);
        nX += nDx;
        nY += nDy;
    }

    missile.dwFlags &= ~0x20000u;
    for (int i = 0; i < nActive; ++i)
    {
        missile.nTargetX = nX;
        missile.nTargetY = nY;
        sub_00000001405371A0(pGame, &missile);
        nX += nDx;
        nY += nDy;
    }

    missile.dwFlags |= 0x20000;
    const int nRemaining = nTotal - nOutside - nActive;
    for (int i = 0; i < nRemaining; ++i)
    {
        missile.nTargetX = nX;
        missile.nTargetY = nY;
        sub_00000001405371A0(pGame, &missile);
        nX += nDx;
        nY += nDy;
    }

    return 1;
}
