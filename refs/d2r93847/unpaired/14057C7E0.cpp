// 0x000000014057C7E0  Source/D2Game/Skills/SkillMonst.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo099_PrimePoisonNova (1.14d, Source/D2Game/SKILLS/SkillMonst.cpp) and D2MOO
// (MIT): a ring of eight poison missiles toward fixed offsets at the first velocity, then every step-th of the
// fifteen in-between offsets at the second.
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
    char _unk0x6A[0x126];
    unsigned int dwCalc[4];                          // +0x190
};

struct D2MissilesTxt
{
    char _unk0x00[0x5C];
    int dwParam[2];                                  // +0x5C
};

struct D2DataTables
{
    char _unk0x00[0x1128];
    unsigned long long nMissileRecords;              // +0x1128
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
    unsigned char pad0048[0x14];
    int nRange;                                      // +0x5C
    unsigned char pad0060[0x10];
    int nInitFunc;                                   // +0x70
    int nInitArg;                                    // +0x74
    unsigned char pad0078[0x20];
};

int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
int D2GAME_GetXAndYFromTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x0000000140432B70
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040
void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E790
extern const int gnPrimePoisonNovaX[16];   // 0x0000000141D3E6D0
extern const int gnPrimePoisonNovaY[16];   // 0x0000000141D3E710
D2UnitStrc* sub_00000001405371A0(D2GameStrc*, D2MissileStrc*);   // 0x00000001405371A0
void sub_00000001403376D0(int* pX, int* pY);   // 0x00000001403376D0
void sub_0000000140337750(int* pX, int* pY);   // 0x0000000140337750
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
void sub_000000014034D990(D2UnitStrc* pUnit, int nParam);   // 0x000000014034D990
void UNITS_SetFrameCount(D2UnitStrc* pUnit, int nFrames);   // 0x000000014034D8C0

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

// 0x000000014057C7E0
int SKILLS_SrvDo099_PrimePoisonNova(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    const int nMissileId = pSkillsTxtRecord->wSrvMissileA;
#line 1585 "D2Game\\src\\Skills\\SkillMonst.cpp"
    D2_ASSERT(nMissileId >= 0 && nMissileId < NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nMissileRecords));
    if (nMissileId < 0 || nMissileId >= NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nMissileRecords))
    {
        return 0;
    }

    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, nMissileId);
    if (!pMissilesTxtRecord)
    {
        return 0;
    }

    UNITS_SetUnitFlag40(pUnit, 1);
    D2MissileStrc missileParams = {};
    missileParams.dwFlags = 31;
    missileParams.pOwner = pUnit;
    missileParams.pOrigin = pUnit;
    missileParams.nMissile = nMissileId;
    missileParams.nX = UNITS_GetClientX(pUnit);
    missileParams.nY = UNITS_GetClientY(pUnit);
    missileParams.nSkillLevel = nSkillLevel;
    missileParams.nLoops = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
    missileParams.nVelocity = pMissilesTxtRecord->dwParam[0] << 6;
    const int nCalcStep = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[1], nSkillId, nSkillLevel);
    const int nStep = nCalcStep < 1 ? 1 : nCalcStep;

    for (int i = 0; i < 16; i += 2)
    {
        missileParams.nTargetX = gnPrimePoisonNovaX[i];
        missileParams.nTargetY = gnPrimePoisonNovaY[i];
        sub_00000001405371A0(pGame, &missileParams);
    }

    missileParams.nVelocity = pMissilesTxtRecord->dwParam[1] << 6;
    if (nStep > 1)
    {
        for (int i = 0; i < 15; i += nStep)
        {
            missileParams.nTargetX = gnPrimePoisonNovaX[i + 1];
            missileParams.nTargetY = gnPrimePoisonNovaY[i + 1];
            sub_00000001405371A0(pGame, &missileParams);
        }
    }

    return 1;
}
