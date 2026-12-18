// 0x000000014018D6C0  Source/D2Client/Game/TargetingController.cpp
// D2R-only (controller targeting): the best score of a target over the controller's class ids (a blz::vector of
// ints at +0x1760): each scored as 0x14018B350 does (inlined: the target's float position, its relation to the
// player, 0x14018AF30), the largest kept; -1 when there are none.
#include "D2Assert.h"

struct D2DynamicPathStrc;
struct IntVector
{
    int* pData;                                      // +0x00
    unsigned long long nSize;                        // +0x08
};

struct TargetingController
{
    char _unk0x0000[0x1760];
    IntVector tClassIds;                             // +0x1760
};
struct TargetingEntry;

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    unsigned int nX;                                 // +0x10
    unsigned int nY;                                 // +0x14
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

struct D2Vec2f
{
    float fX;                                        // +0x00
    float fY;                                        // +0x04
};

int PATH_GetPrecisionX(const D2DynamicPathStrc* pPath); // 0x00000001402EF880
int PATH_GetPrecisionY(const D2DynamicPathStrc* pPath); // 0x00000001403419F0
int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
int sub_000000014018E390(TargetingController* pController, D2UnitStrc* pPlayer, D2UnitStrc* pTarget);   // 0x000000014018E390
// iblis: differs the entry is a unit: 0x14018B350 reads its type and path behind CmnAccess's unit assert before passing it here
float sub_000000014018AF30(TargetingController* pController, D2UnitStrc* pPlayer, D2Vec2f* pPosition, int nRelation, int nClassId);   // 0x000000014018AF30

inline unsigned int UNITS_GetX(const D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        return pUnit->pDynamicPath ? static_cast<unsigned int>(PATH_GetXPosition(pUnit->pDynamicPath)) : 0;
    }
}

static unsigned int UNITS_GetY(const D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        return pUnit->pDynamicPath ? static_cast<unsigned int>(PATH_GetYPosition(pUnit->pDynamicPath)) : 0;
    }
}

inline void UNITS_GetFloatPosition(const D2UnitStrc* pUnit, D2Vec2f* pPosition)
{
#line 1767 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        pPosition->fX = static_cast<float>(UNITS_GetX(pUnit));
        pPosition->fY = static_cast<float>(UNITS_GetY(pUnit));
        break;
    default:
        if (pUnit->pDynamicPath)
        {
            pPosition->fX = PATH_GetPrecisionX(pUnit->pDynamicPath) * (1.0f / 65536.0f);
            pPosition->fY = PATH_GetPrecisionY(pUnit->pDynamicPath) * (1.0f / 65536.0f);
        }
        break;
    }
}

// 0x000000014018D6C0
float sub_000000014018D6C0(TargetingController* pController, D2UnitStrc* pPlayer, D2UnitStrc* pTarget)
{
    float fBest = -1.0f;
    for (int* pClassId = pController->tClassIds.pData; pClassId != pController->tClassIds.pData + pController->tClassIds.nSize; ++pClassId)
    {
        const int nClassId = *pClassId;
        D2Vec2f tPosition;
        UNITS_GetFloatPosition(pTarget, &tPosition);
        int const tArg3 = sub_000000014018E390(pController, pPlayer, pTarget);
        const float fScore = sub_000000014018AF30(pController, pPlayer, &tPosition, tArg3, nClassId);
        fBest = fScore > fBest ? fScore : fBest;
    }

    return fBest;
}
