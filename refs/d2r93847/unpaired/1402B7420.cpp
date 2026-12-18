// 0x00000001402B7420  Source/D2Client/Skills/SkillsEMon.cpp
// Client skill do function 108 (Charged Bolt Disk, D2R): the client side of server do 171 (0x140579280): a pattern
// of dwCalc[0] of the skill's missile (0x1402B35F0) from the caster with missile init function 6.
#include "D2Assert.h"

struct D2DynamicPathStrc;

struct D2StaticPathStrc
{
    unsigned char pad0000[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                         // +0x00
    unsigned char pad0004[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        D2StaticPathStrc* pStaticPath;               // +0x38
    };
};

struct D2SkillsTxt
{
    char _unk0x00[0x190];
    unsigned int dwCalc[1];                          // +0x190
};

struct D2DataTables
{
    char _unk0x00[0x1128];
    unsigned long long nMissileRecords;              // +0x1128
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
    unsigned char pad006c[0x4];
    int nInitFunc;                                   // +0x70
    unsigned char pad0074[0x24];
};

void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E790
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int sub_00000001402B35F0(D2UnitStrc* pUnit, int nSkillId);   // 0x00000001402B35F0
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
void sub_0000000140215860(int nCount, D2MissileStrc* pParams);   // 0x0000000140215860
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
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

// 0x00000001402B7420
int sub_00000001402B7420(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    UNITS_SetUnitFlag40(pUnit, 1);

    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    const int nMissileId = sub_00000001402B35F0(pUnit, nSkillId);
#line 1179 "D2Client\\src\\Skills\\SkillsEMon.cpp"
    D2_ASSERT(nMissileId >= 0 && nMissileId < NarrowCast<int>(DATATBLS_GetDataTables(nDataSet)->nMissileRecords));
    if (nMissileId < 0 || nMissileId >= NarrowCast<int>(DATATBLS_GetDataTables(nDataSet)->nMissileRecords))
    {
        return 0;
    }

    const int nCount = sub_00000001403B5160(nDataSet, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);

    D2MissileStrc missileParams = {};
    missileParams.dwFlags = 3;
    missileParams.pOwner = pUnit;
    missileParams.nX = UNITS_GetClientX(pUnit);
    missileParams.nY = UNITS_GetClientY(pUnit);
    missileParams.nSkill = nSkillId;
    missileParams.nSkillLevel = nSkillLevel;
    missileParams.nMissile = nMissileId;
    missileParams.nInitFunc = 6;
    sub_0000000140215860(nCount, &missileParams);
    return 1;
}
