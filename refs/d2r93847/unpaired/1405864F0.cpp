// 0x00000001405864F0  D2Game\src\Skills\SkillEMonst.cpp
// Server skill do function 126 (Iblis-Codex SKILLS_SrvDo126_ImpInferno, 1.14d 0x005D1350): the imp breathes the
// skill's first server missile at its target and keeps the inferno going until the skill's end frame. D2R reads the
// missile record through the CmnAccess accessor, asserts the unit's path, and resets the events inline.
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

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

struct D2SkillStrc
{
    char _unk0x00[0x24];
    int nParam1;                                     // +0x24
};

struct D2SkillsTxt
{
    char _unk0x00[0x68];
    short wSrvMissileA;                              // +0x68
    char _unk0x6A[0x12A];
    unsigned int dwCalc2;                            // +0x194
};

struct D2MissilesTxt
{
    char _unk0x00[0x60];
    int dwParam2;                                    // +0x60
    char _unk0x64[0x5C];
    unsigned char nVel;                              // +0xC0
    unsigned char nVelLev;                           // +0xC1
    char _unk0xC2[0x1CC - 0xC2];
};

struct D2MissileStrc
{
    unsigned int dwFlags;                            // +0x00
    char _unk0x04[0x4];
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
    unsigned char pad0044[0x54];
};

using Size = unsigned long long;

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const Size* pValue, const Size* pSize);   // 0x0000000140075BF0

template<class Row> struct TxtVector
{
    const Row* pData;                                // +0x00
    Size nSize;                                      // +0x08

    __forceinline const Row& operator[](Size n) const
    {
        if (n >= nSize)
        {
            if ([&n, this](...) -> bool
            {
#line 459 "package_cache\\blz\\3.11.4\\include\\blz\\vector.h"
                static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n < m_size" };
                return D2_ReportSizeComparison(&site, &n, &nSize);
            }())
                __debugbreak();
        }
        return pData[n];
    }
};

struct D2DataTables
{
    unsigned char pad0000[0x1120];
    TxtVector<D2MissilesTxt> tMissiles;              // +0x1120
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
void PATH_SetTargetPoint(D2DynamicPathStrc* pPath, int nTargetX, int nTargetY);   // 0x0000000140342A50
void UNITS_SetTargetUnit(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014034E0C0
int UNITS_GetPathTargetX(const D2UnitStrc* pUnit);   // 0x000000014034B8F0
int UNITS_GetPathTargetY(const D2UnitStrc* pUnit);   // 0x000000014034B940
D2UnitStrc* sub_00000001405371A0(D2GameStrc* pGame, D2MissileStrc* pMissileParams);   // 0x00000001405371A0
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
void sub_0000000140342860(D2DynamicPathStrc* pPath, unsigned char nDistance);   // 0x0000000140342860
void sub_00000001403BDBC0(D2UnitStrc* pMissile, int nFrames);   // 0x00000001403BDBC0
void sub_00000001403BD450(D2UnitStrc* pMissile, int nFrames);   // 0x00000001403BD450
void sub_000000014057D9F0(const D2SkillsTxt* pSkillsTxtRecord, D2UnitStrc* pUnit);   // 0x000000014057D9F0
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nArg);   // 0x000000014048B890
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

inline const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned char nDataSet, int nId)
{
    const D2DataTables* pTables = DATATBLS_GetDataTables(nDataSet);
#line 990 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(nId >= 0 && static_cast<Size>(nId) < pTables->tMissiles.nSize);
    if (nId < 0 || static_cast<Size>(nId) >= pTables->tMissiles.nSize)
    {
        return nullptr;
    }

    return &pTables->tMissiles[nId];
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
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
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

// 0x00000001405864F0
int SKILLS_SrvDo126_ImpInferno(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    const int nMissileId = pSkillsTxtRecord->wSrvMissileA;
    if (nMissileId <= 0 || nMissileId >= NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->tMissiles.nSize))
    {
        return 0;
    }

    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, nMissileId);
    if (!pMissilesTxtRecord)
    {
        return 0;
    }

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return 0;
    }

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (pTarget)
    {
        D2DynamicPathStrc* pPath = sub_000000014034AE80(pUnit);
#line 147 "D2Game\\src\\Skills\\SkillEMonst.cpp"
        D2_ASSERT(pPath);
        if (pPath)
        {
            PATH_SetTargetPoint(pPath, UNITS_GetClientX(pTarget), UNITS_GetClientY(pTarget));
            UNITS_SetTargetUnit(pUnit, pTarget);
        }
    }

    D2MissileStrc missileParams = {};
    missileParams.dwFlags = 0x25;
    missileParams.pOwner = pUnit;
    missileParams.nX = UNITS_GetClientX(pUnit);
    missileParams.nY = UNITS_GetClientY(pUnit);
    missileParams.nSkill = nSkillId;
    missileParams.nSkillLevel = nSkillLevel;
    missileParams.nMissile = nMissileId;
    missileParams.nVelocity = pMissilesTxtRecord->nVel + nSkillLevel * pMissilesTxtRecord->nVelLev / 8;
    missileParams.nTargetX = UNITS_GetPathTargetX(pUnit);
    missileParams.nTargetY = UNITS_GetPathTargetY(pUnit);

    D2UnitStrc* pMissile = sub_00000001405371A0(pGame, &missileParams);
    if (pMissile)
    {
        const int nFrame = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc2, nSkillId, nSkillLevel) + pMissilesTxtRecord->dwParam2;
        sub_0000000140342860(sub_000000014034AE80(pMissile), nFrame);
        sub_00000001403BDBC0(pMissile, nFrame);
        sub_00000001403BD450(pMissile, nFrame);
    }

    sub_000000014057D9F0(pSkillsTxtRecord, pUnit);

    if (pGame->dwGameFrame < pSkill->nParam1 && STATES_CheckState(pUnit, 12))
    {
        EVENT_DeleteEvent(pGame, pUnit, 1, 0);
        EVENT_SetEvent(pGame, pUnit, 0, pGame->dwGameFrame + 3, 0, 0, 0);
    }
    else
    {
        EVENT_DeleteEvent(pGame, pUnit, 0, 0);
        EVENT_SetEvent(pGame, pUnit, 2, pGame->dwGameFrame + 13, 0, 0, 0);
    }

    return 1;
}
