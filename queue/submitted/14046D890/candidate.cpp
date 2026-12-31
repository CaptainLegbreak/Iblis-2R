#include "D2Assert.h"

struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};
struct D2StaticPathStrc
{
    char pad00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2PlayerDataStrc
{
    char pad000[0x1C0];
    int nLastX;                             // 0x1C0
    int nLastY;                             // 0x1C4
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int dwAnimMode;                         // 0x0C
    D2PlayerDataStrc* pPlayerData;          // 0x10
    char pad18[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
};
struct D2GameStrc;
struct D2ActiveRoomStrc;
struct PetMoveParams_14046D890
{
    int n00;                                // 0x00
    int nMaxDistance;                       // 0x04
    int n08;                                // 0x08
    int n0C;                                // 0x0C
};

int sub_00000001403BAC50(D2UnitStrc* pUnit, int nX, int nY);   // 0x00000001403BAC50
bool sub_000000014032F4C0(D2UnitStrc* pUnit);   // 0x000000014032F4C0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
int sub_00000001401F8120(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x00000001401F8120
bool sub_000000014046CF70(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMode, PetMoveParams_14046D890* pParams);   // 0x000000014046CF70

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;

    }
}
inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;

    }
}
inline int UNITS_GetSquaredDistance(D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    const int nY = UNITS_GetYPosition(pTarget);
    const int nX = UNITS_GetXPosition(pTarget);
    return sub_00000001403BAC50(pUnit, nX, nY);
}
inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}
inline D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType == 0);
    return pUnit->pPlayerData;
}

// Chooses how a pet follows its target from the distance, the collision areas both stand in and the target's state, then
// moves it.
// 0x000000014046D890
bool sub_000000014046D890(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, PetMoveParams_14046D890* pParams)
{
    if (!pUnit)
        return false;
    int nMode = 2;
    if (pTarget)
    {
        const int nDistance = UNITS_GetSquaredDistance(pUnit, pTarget);
        const bool bTargetActive = sub_000000014032F4C0(pTarget);
        const int nTargetY = UNITS_GetYPosition(pTarget);
        const int nTargetX = UNITS_GetXPosition(pTarget);
        D2ActiveRoomStrc* pTargetRoom = UNITS_GetRoom(pTarget);
        const int nTargetLevel = sub_00000001401F8120(pTargetRoom, nTargetX, nTargetY);
        const int nY = UNITS_GetYPosition(pUnit);
        const int nX = UNITS_GetXPosition(pUnit);
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
        const int nLevel = sub_00000001401F8120(pRoom, nX, nY);
        D2PlayerDataStrc* pPlayerData = UNITS_GetUnitType(pTarget) == 0 ? UNITS_GetPlayerData(pTarget) : nullptr;
        if (nDistance > pParams->nMaxDistance)
            nMode = 3;
        else if (nDistance > 100)
            nMode = 1;
        else if (nTargetLevel != nLevel)
            nMode = 1;
        else if (bTargetActive)
            nMode = 0;
        else if (pPlayerData && sub_00000001403BAC50(pUnit, pPlayerData->nLastX, pPlayerData->nLastY) < 36)
            nMode = 4;
        else if (nDistance <= 4)
            nMode = 5;
    }
    if (pParams->n0C <= 0 && nMode == 2)
        return false;
    return sub_000000014046CF70(pGame, pUnit, pTarget, nMode, pParams);
}
