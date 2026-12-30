#include "D2Assert.h"
#include <string.h>

struct D2UnitStrc;
struct D2GameStrc
{
    char p000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x69];
    unsigned int dwGameFrame;               // 0x170
};
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct D2DynamicPathStrc
{
    unsigned short nOffsetX;                // 0x00
    unsigned short nX;                      // 0x02
    unsigned short nOffsetY;                // 0x04
    unsigned short nY;                      // 0x06
};
struct D2StaticPathStrc
{
    char p00[0x10];
    D2CoordStrc tCoord;                     // 0x10
};
struct D2ActiveRoomStrc
{
    char p00[0xA8];
    D2UnitStrc* pUnitFirst;                 // 0xA8
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    char p010[0x28];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;
    };
    char p040[0x120];
    D2UnitStrc* pRoomNext;                  // 0x160
};
struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                      // 0x00
    D2UnitStrc* hObject;                    // 0x08
    D2UnitStrc* pPlayer;                    // 0x10
    void* pControl;                         // 0x18
    int nObjectIdx;                         // 0x20
};
struct D2ObjectsTxt
{
    char p000[0x98];
    unsigned int dwFrameCnt[8];             // 0x098
    char p0B8[0xB0];
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x0000000140238380
// iblis: differs the same object under the type this unit uses
D2ObjectsTxt* sub_0000000140254330(unsigned char nVersion, unsigned int nId);   // 0x0000000140254330
// iblis: differs the same object under the type this unit uses
int UNITS_GetDistanceToOtherUnit(D2UnitStrc* pFirst, D2UnitStrc* pSecond);   // 0x00000001402818C0
void EVENT_ScheduleTimer(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x00000001402EC000
void sub_00000001404486B0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nUnused);   // 0x00000001404486B0

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwUnitType : 6;
}
inline int UNITS_GetMode(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->mode : 0;
}
inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwClassId : -1;
}
inline D2UnitStrc* DUNGEON_GetFirstUnit(D2ActiveRoomStrc* pRoom)
{
    D2_ASSERT(pRoom);
    return pRoom->pUnitFirst;
}
inline D2UnitStrc* UNITS_GetRoomNext(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pRoomNext;
}
inline void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord)
{
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        *pCoord = pUnit->pStaticPath->tCoord;
        break;
    default:
        if (pUnit->pDynamicPath)
        {
            pCoord->nX = pUnit->pDynamicPath->nX;
            pCoord->nY = pUnit->pDynamicPath->nY;
        }
        else
        {
            pCoord->nX = 0;
            pCoord->nY = 0;
        }
        break;
    }
}
inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tCoord.nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nX;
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
        return pUnit->pStaticPath->tCoord.nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nY;
        return 0;
    }
}
inline int D2_Abs(int n)
{
    return n < 0 ? -n : n;
}
inline bool UNITS_IsInRange(D2UnitStrc* pUnit, const D2CoordStrc* pCoord, int nDistance)
{
    const int nX = D2_Abs(pCoord->nX - UNITS_GetXPosition(pUnit));
    const int nY = D2_Abs(pCoord->nY - UNITS_GetYPosition(pUnit));
    return nX * nX + nY * nY <= nDistance * nDistance;
}

int sub_0000000140393B00(D2ObjOperateFnStrc* pOp);

// The whole of 0x0000000140393E60, inlined here.
__forceinline int OBJECTS_OperateBarrel(D2ObjOperateFnStrc* pOp)
{
    if (UNITS_GetMode(pOp->hObject) != 0)
        return 0;
    UNITS_ChangeAnimMode(pOp->hObject, 1);
    sub_0000000140393B00(pOp);
    D2ObjectsTxt* pObjectsTxt = sub_0000000140254330(pOp->pGame->nItemsTxtVersion, pOp->nObjectIdx);
    EVENT_ScheduleTimer(pOp->pGame, pOp->hObject, 1, pOp->pGame->dwGameFrame + (pObjectsTxt->dwFrameCnt[1] >> 8) + 1, nullptr, 0, 0, 0);
    D2_ASSERT(UNITS_GetMode(pOp->hObject) != 0);
    return 1;
}

// An exploding barrel's blast: hurts the players and monsters next to it and sets off the other barrels.
// 0x0000000140393B00
int sub_0000000140393B00(D2ObjOperateFnStrc* pOp)
{
    D2ObjOperateFnStrc tOp;
    tOp = *pOp;
    D2CoordStrc tCoord;
    UNITS_GetCoords(pOp->hObject, &tCoord);
    D2UnitStrc* pUnit = DUNGEON_GetFirstUnit(UNITS_GetRoom(pOp->hObject));
    while (pUnit)
    {
        const int nType = UNITS_GetUnitType(pUnit);
        const int nMode = UNITS_GetMode(pUnit);
        if (pUnit == pOp->hObject || nType == 5)
        {
            pUnit = UNITS_GetRoomNext(pUnit);
            continue;
        }
        if (nType == 0)
        {
            if (nMode != 17 && UNITS_IsInRange(pUnit, &tCoord, 3))
                sub_00000001404486B0(pOp->pGame, pOp->hObject, pUnit, 0);
        }
        else if (nType == 1)
        {
            if (nMode != 12 && UNITS_IsInRange(pUnit, &tCoord, 3))
                sub_00000001404486B0(pOp->pGame, pOp->hObject, pUnit, 0);
        }
        else if (nType == 2 && UNITS_GetClassId(pUnit) == 11 && UNITS_GetMode(pUnit) == 0 && UNITS_GetDistanceToOtherUnit(pOp->hObject, pUnit) <= 2)
        {
            tOp.hObject = pUnit;
            OBJECTS_OperateBarrel(&tOp);
        }
        pUnit = UNITS_GetRoomNext(pUnit);
    } 
    return 0;
}
