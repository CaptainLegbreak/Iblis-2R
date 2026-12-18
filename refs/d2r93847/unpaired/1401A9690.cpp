// 0x00000001401A9690  D2Client\src\Unit\Missile.cpp
// Client missile function: every cltparam3 frames spawns cltsubmissile1 at a random spot around the missile
// (cltparam2) heading a random offset away (cltparam1), then does the plain move. After Iblis-Codex's
// MISSILE_CltDoPickSubMissile (1.14d 0x004D4DC0); D2R counts elapsed frames, rolls the target offset first, copies
// the unit cast id into the new missile's parameters and calls 0x1403BD340 after creating it.
#include "D2Assert.h"

struct D2SeedStrc;
struct D2DynamicPathStrc;

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    int dwUnitType;                                  // +0x00
    char _unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        D2StaticPathStrc* pStaticPath;               // +0x38
    };
};

struct D2MissilesTxt
{
    char _unk0x00[0x40];
    short wCltSubMissile[1];                         // +0x40
    char _unk0x42[0x3A];
    int dwCltParam[3];                               // +0x7C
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
    int nCastId;                                    // +0x68
    unsigned char pad006C[0x2C];
};

unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned char nDataSet, int nId);   // 0x0000000140166040
// iblis: differs the call zero-extends the data set again (movzx ecx, bl), so this caller sees an unsigned char parameter
int MISSILE_GetFramesElapsed(const D2UnitStrc* pMissile); // 0x00000001403BB0F0
void sub_00000001401B5380(D2UnitStrc* pMissile, float fFrames); // 0x00000001401B5380
void sub_00000001401B8500(D2UnitStrc* pMissile); // 0x00000001401B8500
D2SeedStrc* sub_000000014034A1E0(D2UnitStrc*); // 0x000000014034A1E0
int sub_0000000140153B00(D2SeedStrc* pSeed, int nMax);   // 0x0000000140153B00
int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
D2UnitStrc* sub_000000014009A7B0(D2UnitStrc* pMissile); // 0x000000014009A7B0
int sub_00000001403BC450(D2UnitStrc* pMissile); // 0x00000001403BC450
int sub_00000001403BB470(D2UnitStrc* pMissile); // 0x00000001403BB470
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
D2UnitStrc* sub_00000001401B7760_CreateMissile(D2MissileStrc* pParams, int nUnused);   // 0x00000001401B7760
void sub_00000001403BD340(D2UnitStrc* pMissile); // 0x00000001403BD340

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

inline int UNITS_GetClientX(const D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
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

inline int UNITS_GetClientY(const D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
    }
}

// 0x00000001401A9690
void sub_00000001401A9690(D2UnitStrc* pMissile, float fFrames)
{
    const unsigned char nDataSet = UNITS_GetDataSet(pMissile);
#line 1707 "D2Client\\src\\Unit\\Missile.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord || pMissilesTxtRecord->wCltSubMissile[0] < 0)
    {
        sub_00000001401B8500(pMissile);
        return;
    }

    const int nFrequency = pMissilesTxtRecord->dwCltParam[2] < 1 ? 1 : pMissilesTxtRecord->dwCltParam[2];
    if (MISSILE_GetFramesElapsed(pMissile) % nFrequency)
    {
        sub_00000001401B5380(pMissile, fFrames);
        return;
    }

    D2SeedStrc* pSeed = sub_000000014034A1E0(pMissile);
    const int nOffsetX = sub_0000000140153B00(pSeed, 2 * pMissilesTxtRecord->dwCltParam[0] + 1) - pMissilesTxtRecord->dwCltParam[0];
    const int nOffsetY = sub_0000000140153B00(pSeed, 2 * pMissilesTxtRecord->dwCltParam[0] + 1) - pMissilesTxtRecord->dwCltParam[0];

    const int nX = UNITS_GetClientX(pMissile) + sub_0000000140153B00(pSeed, 2 * pMissilesTxtRecord->dwCltParam[1] + 1) - pMissilesTxtRecord->dwCltParam[1];
    const int nY = UNITS_GetClientY(pMissile) + sub_0000000140153B00(pSeed, 2 * pMissilesTxtRecord->dwCltParam[1] + 1) - pMissilesTxtRecord->dwCltParam[1];

    D2MissileStrc tParams;
    memset(&tParams, 0, sizeof(tParams));
    tParams.dwFlags = 0x21;
    tParams.pOwner = sub_000000014009A7B0(pMissile);
    tParams.nX = nX;
    tParams.nY = nY;
    tParams.nTargetX = nX + nOffsetX;
    tParams.nTargetY = nY + nOffsetY;
    tParams.nSkill = sub_00000001403BC450(pMissile);
    tParams.nSkillLevel = sub_00000001403BB470(pMissile);
    tParams.nCastId = GetUnitCastId(pMissile);
    tParams.nMissile = pMissilesTxtRecord->wCltSubMissile[0];
    sub_00000001401B7760_CreateMissile(&tParams, 0);
    sub_00000001403BD340(pMissile);
    sub_00000001401B5380(pMissile, fFrames);
}
