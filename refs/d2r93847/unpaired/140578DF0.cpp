// 0x0000000140578DF0  Source/D2Game/Skills/SkillMonst.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo088_AndrialSpray (1.14d, Source/D2Game/SKILLS/SkillMonst.cpp) and D2MOO (MIT):
// Andariel's poison spray sweeps in front of her: for every animation frame passed since the last tick (frames 4 to
// 12 of the attack) it throws one missile at the next point of the sweep. D2R asserts the missile row and catches up
// on all the frames of the tick instead of one.
#include "D2Assert.h"

struct D2DynamicPathStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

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
    unsigned char pad0040[0x1C];
    int nCurrentFramePrecise;                        // +0x5C
    int nPreviousFramePrecise;                       // +0x60
};

struct D2SkillStrc
{
    char _unk0x00[0x24];
    int nParam1;                                     // +0x24
    int nParam2;                                     // +0x28
};

struct D2SkillsTxt
{
    char _unk0x00[0x68];
    short wSrvMissileA;                              // +0x68
};

struct D2DataTables
{
    char _unk0x00[0x1128];
    unsigned long long nMissileRecords;      // +0x1128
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
    unsigned char pad0044[0x54];
};

extern const unsigned char gnAndrialSprayOffsets[9 * 8];   // 0x0000000141D3E640
extern const unsigned char gnAndrialSprayDirections[8];   // 0x0000000141D3E688

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
int D2GAME_GetXAndYFromTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x0000000140432B70
int UNITS_GetDirectionToPoint(const D2UnitStrc* pUnit, int nX, int nY);   // 0x0000000140349B70
unsigned char sub_00000001403AEB30(unsigned char nDirection);   // 0x00000001403AEB30
void sub_00000001403AEB40(unsigned char nDirection, int* pX, int* pY);   // 0x00000001403AEB40
D2UnitStrc* sub_00000001405371A0(D2GameStrc* pGame, D2MissileStrc* pParams); // 0x00000001405371A0
int PATH_GetXPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A30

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

// 0x0000000140578DF0
int SKILLS_SrvDo088_AndrialSpray(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    const int nMissileId = pSkillsTxtRecord->wSrvMissileA;
#line 396 "D2Game\\src\\Skills\\SkillMonst.cpp"
    D2_ASSERT(nMissileId >= 0 && nMissileId < NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nMissileRecords));
    if (nMissileId < 0 || nMissileId >= NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nMissileRecords))
    {
        return 0;
    }

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return 0;
    }

    int nX = pSkill->nParam1;
    int nY = pSkill->nParam2;
    if (!nX || !nY)
    {
        if (!D2GAME_GetXAndYFromTargetUnit(pGame, pUnit, &nX, &nY))
        {
            return 0;
        }
    }

    const unsigned char nDirection = UNITS_GetDirectionToPoint(pUnit, nX, nY);
    const unsigned char nIndex = sub_00000001403AEB30(nDirection) & 7;

    nX = UNITS_GetClientX(pUnit);
    nY = UNITS_GetClientY(pUnit);

    int nOffsetX;
    int nOffsetY;
    sub_00000001403AEB40(gnAndrialSprayDirections[nIndex], &nOffsetX, &nOffsetY);
    nX += nOffsetX;
    nY += nOffsetY;

    const long long nLastFrame = pUnit->nCurrentFramePrecise >> 8;
    for (long long nFrame = (pUnit->nPreviousFramePrecise >> 8) + 1; nFrame <= nLastFrame; ++nFrame)
    {
        if (nFrame >= 4 && nFrame < 13)
        {
            const unsigned char nSprayDirection = gnAndrialSprayOffsets[9 * nIndex + nFrame - 4];
            if (nSprayDirection != 99)
            {
                sub_00000001403AEB40(nSprayDirection, &nOffsetX, &nOffsetY);
                nX += nOffsetX;
                nY += nOffsetY;
            }

            D2MissileStrc missileParams = {};
            missileParams.dwFlags = 0x20;
            missileParams.pOwner = pUnit;
            missileParams.pOrigin = pUnit;
            missileParams.nTargetX = nX;
            missileParams.nTargetY = nY;
            missileParams.nSkillLevel = nSkillLevel;
            missileParams.nMissile = nMissileId;
            sub_00000001405371A0(pGame, &missileParams);
        }
    }

    return 1;
}
