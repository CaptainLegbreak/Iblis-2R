// 0x0000000140459C20  Source/D2Game/Missiles/MissMode.cpp
// Adapted from Iblis-Codex MISSMODE_SrvDo21_Distraction (1.14d 0x005AF590): spawns the sub missile on entering a new
// subtile (D2R's missile create takes the cast id too; the position through CmnAccess.h's inline accessors), then
// runs the blade creeper behaviour (srvdo 20, inlined here as in the original).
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
    short wSubMissile;                               // +0x3A
};

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
int sub_0000000140381810(D2DynamicPathStrc* pPath);   // 0x0000000140381810
int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
int sub_00000001403BB470(D2UnitStrc* pMissile);   // 0x00000001403BB470
int sub_00000001403BC450(D2UnitStrc* pMissile);   // 0x00000001403BC450
D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
void sub_0000000140433700(D2GameStrc* pGame, D2UnitStrc* pOwner, int nSkillId, int nSkillLevel, int nCastId, int nMissile, int nX, int nY);   // 0x0000000140433700
int sub_000000014034C2C0(D2UnitStrc* pUnit);   // 0x000000014034C2C0
void sub_00000001404639A0(D2GameStrc* pGame, D2UnitStrc* pMissile, int nParam1, int nParam2);   // 0x00000001404639A0
void sub_0000000140466A40(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pTarget);   // 0x0000000140466A40
void sub_00000001403BD450(D2UnitStrc* pMissile, int nFrames);   // 0x00000001403BD450
int sub_0000000140463100(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x0000000140463100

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

static __forceinline int MISSMODE_SrvDo20_BladeCreeper(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pOwner || sub_000000014034C2C0(pOwner))
    {
        sub_00000001404639A0(pGame, pMissile, 0, 1);
        return 2;
    }

    sub_0000000140466A40(pGame, pMissile, SUNIT_GetOwner(pGame, pMissile));
    sub_00000001403BD450(pMissile, 10);
    sub_0000000140463100(pGame, pMissile);
    return 1;
}

// 0x0000000140459C20
int MISSMODE_SrvDo21_Distraction(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
#line 2312 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord)
    {
        return 2;
    }

    if (pMissilesTxtRecord->wSubMissile && sub_0000000140381810(sub_000000014034AE80(pMissile)))
    {
        const int nY = UNITS_GetClientY(pMissile);
        const int nX = UNITS_GetClientX(pMissile);
        const int nMissile = pMissilesTxtRecord->wSubMissile;
        const int nCastId = GetUnitCastId(pMissile);
        const int nLevel = sub_00000001403BB470(pMissile);
        const int nSkill = sub_00000001403BC450(pMissile);
        D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
        sub_0000000140433700(pGame, pOwner, nSkill, nLevel, nCastId, nMissile, nX, nY);
    }

    return MISSMODE_SrvDo20_BladeCreeper(pGame, pMissile);
}
