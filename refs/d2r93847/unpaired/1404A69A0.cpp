#include "D2Assert.h"

struct D2GameStrc { unsigned char padding[0x106]; unsigned char nDataSet; };
struct D2DynamicPathStrc;
struct D2ActiveRoomStrc;
struct D2CoordStrc { int nX; int nY; };
struct D2StaticPathStrc { unsigned char padding[0x10]; D2CoordStrc tGameCoords; };
struct D2UnitStrc
{
    int dwUnitType;
    unsigned char padding[0x34];
    union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; };
};

int sub_00000001401A2D30(unsigned char nDataSet, int nClassId, int nKind); // 0x00000001401A2D30
int PATH_GetUnitCollisionPattern(D2UnitStrc* pUnit); // 0x0000000140341870
int PATH_GetXPosition(D2DynamicPathStrc* hPath); // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* hPath); // 0x0000000140341A30
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit); // 0x000000014034B440
int sub_0000000140364C70(D2ActiveRoomStrc* pRoom, int nX, int nY, int nPattern, int nMask); // 0x0000000140364C70
void AITACTICS_Idle(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames); // 0x00000001404A6D10
void sub_00000001404A6E50(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames); // 0x00000001404A6E50
void sub_00000001404A8320(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nSteps); // 0x00000001404A8320
void* sub_0000000140595750(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg3, void* pArg4, void* pArg5, unsigned char nArg6); // 0x0000000140595750
int sub_0000000140597450(D2UnitStrc* pUnit); // 0x0000000140597450

static inline bool HasStaticPath(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2: case 4: case 5: return true;
    default: return false;
    }
}

static inline int GetUnitY(D2UnitStrc* pUnit)
{
#line 1738 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    if (HasStaticPath(pUnit))
        return pUnit->pStaticPath->tGameCoords.nY;
    return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
}

static inline int GetUnitX(D2UnitStrc* pUnit)
{
    if (HasStaticPath(pUnit))
        return pUnit->pStaticPath->tGameCoords.nX;
    return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
}

static inline int CanWalk(D2GameStrc* pGame, D2UnitStrc* pUnit, int nLine)
{
    const int nClass = UNITS_GetUnitClassId(pUnit, "D2Game\\src\\Ai\\AiTactics.cpp", nLine);
    const unsigned char nDataSet = pGame->nDataSet;
    return sub_00000001401A2D30(nDataSet, nClass, 2);
}

// 0x00000001404A69A0
void* AITACTICS_FindTargetOrIdle(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pTargetArgs, int bChangeMode, int* pDistance, void* pSearchArgs, unsigned char nFlags)
{
    void* pTarget = sub_0000000140595750(pGame, pUnit, pTargetArgs, pDistance, pSearchArgs, nFlags);
    if (pTarget)
        return pTarget;
    if (sub_0000000140597450(pUnit)
        && CanWalk(pGame, pUnit, 39))
    {
        sub_00000001404A8320(pGame, pUnit, 5);
        return nullptr;
    }
    const int nPattern = PATH_GetUnitCollisionPattern(pUnit);
    const int nY = GetUnitY(pUnit);
    const int nX = GetUnitX(pUnit);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (sub_0000000140364C70(pRoom, nX, nY, nPattern, 0x40)
        && CanWalk(pGame, pUnit, 51))
    {
        sub_00000001404A8320(pGame, pUnit, 5);
        return nullptr;
    }

    int nFrames = *pDistance;
    if (nFrames >= 35)
        nFrames = 25;
    else if (nFrames < 25)
        nFrames = 10;
    else
        nFrames -= 10;
    if (bChangeMode)
        AITACTICS_Idle(pGame, pUnit, nFrames);
    else
        sub_00000001404A6E50(pGame, pUnit, nFrames);
    return nullptr;
}
