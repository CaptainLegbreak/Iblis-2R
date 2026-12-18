// 0x000000014018B350  Source/D2Client/Game/TargetingController.cpp
// D2R-only (controller targeting): the score of a target unit for a class id: its position as floats (the dynamic
// path's precise coordinates over 65536, the static path's tiles for types 2, 4 and 5; left unset for a unit
// without a path), the relation 0x14018E390 gives for the player and the target, then 0x14018AF30's score.
#include "D2Assert.h"

struct D2DynamicPathStrc;
struct TargetingController;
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

inline unsigned int UNITS_GetY(const D2UnitStrc* pUnit)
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

// 0x000000014018B350
float sub_000000014018B350(TargetingController* pController, D2UnitStrc* pPlayer, D2UnitStrc* pTarget, int nClassId)
{
    D2Vec2f tPosition;
    UNITS_GetFloatPosition(pTarget, &tPosition);
    return sub_000000014018AF30(pController, pPlayer, &tPosition, sub_000000014018E390(pController, pPlayer, pTarget), nClassId);
}
