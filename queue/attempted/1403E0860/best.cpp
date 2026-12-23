// Sets a unit's path up for a new path type and steps it: distance, type, then the step; when no path comes out and
// the type is one of 2, 7, 9 or 13, falls back to type 15 and steps again. The caller's cached room and target are
// reset when they no longer match. Helpers as in the verified 0x1401C2620 (distance) and 0x14026CD40 (PATH_SetType).
#include "D2Assert.h"

struct D2ActiveRoomStrc;

struct D2DynamicPathStrc
{
    char pad0x00[0x10];
    unsigned short wTargetX;                // 0x10
    unsigned short wTargetY;                // 0x12
    char pad0x14[0x34 - 0x14];
    int dwPathPoints;                       // 0x34
    char pad0x38[0x48 - 0x38];
    unsigned int dwFlags;                   // 0x48
    char pad0x4C[0x50 - 0x4C];
    int eType;                              // 0x50
    int ePrevType;                          // 0x54
    char pad0x58[0x70 - 0x58];
    D2ActiveRoomStrc* pRoom;                // 0x70
    char pad0x78[0xBC - 0x78];
    unsigned char nDistance;                // 0xBC
    unsigned char bDistMax;                 // 0xBD
    char pad0xBE[0xC4 - 0xBE];
    int nDirOffset;                         // 0xC4
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char pad0x04[0x38 - 0x04];
    D2DynamicPathStrc* pDynamicPath;        // 0x38
    char pad0x40[0x124 - 0x40];
    unsigned int dwFlags;                   // 0x124
};

struct PathCache_1403E0860
{
    unsigned short wSteps;                  // 0x00
    char pad0x02[0x08 - 0x02];
    D2ActiveRoomStrc* pRoom;                // 0x08
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};

void sub_000000014026CD40(D2DynamicPathStrc* pPath, int nType);   // 0x000000014026CD40
// iblis: differs the same object, seen through the types this unit names
int sub_000000014026B2A0(D2DynamicPathStrc* pPath, D2UnitStrc* pUnit, int nArg3, int nArg4);   // 0x000000014026B2A0
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0

// The helpers defined inline have no call here: the link inlined them.
inline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

inline void PATH_SetDistance(D2DynamicPathStrc* pPath, unsigned char nDistance)
{
    if (pPath)
    {
        nDistance = nDistance < 0x4D ? nDistance : 0x4D;
        pPath->bDistMax = nDistance;
        pPath->nDistance = nDistance;
    }
}

inline D2ActiveRoomStrc* PATH_GetRoom(D2DynamicPathStrc* pPath)
{
    if (pPath)
        return pPath->pRoom;
    return nullptr;
}

inline void PATH_SetType15(D2DynamicPathStrc* pPath)
{
    pPath->eType = 15;
    pPath->dwFlags = 0x800 | (pPath->dwFlags & 0xFFF800FF);
    pPath->nDirOffset = 0;
    D2_ASSERT(pPath->ePrevType != 11);
    D2_ASSERT(pPath->ePrevType != 8);
}

// 0x00000001403E0860
int sub_00000001403E0860(D2UnitStrc* pUnit, int nType, PathCache_1403E0860* pCache, unsigned char nDistance)
{
    D2DynamicPathStrc* pPath = UNITS_GetDynamicPath(pUnit);
    PATH_SetDistance(pPath, nDistance);
    D2ActiveRoomStrc* pRoom = PATH_GetRoom(pPath);
    const int nX = pPath->wTargetX;
    const int nY = pPath->wTargetY;
    if (pRoom != pCache->pRoom || nX != pCache->nX || nY != pCache->nY)
    {
        pCache->pRoom = pRoom;
        pCache->nX = nX;
        pCache->nY = nY;
        pCache->wSteps = 0;
    }

    sub_000000014026CD40(pPath, nType);
    sub_000000014026B2A0(pPath, pUnit, 0, 1);
    if (pPath->dwPathPoints)
    {
        sub_00000001402AA2B0(pUnit);
        pUnit->dwFlags |= 1;
        pCache->wSteps = 0;
        return nType;
    }

    switch (nType)
    {
    case 2:
    case 7:
    case 9:
    case 13:
        sub_00000001402AA2B0(pUnit);
        pUnit->dwFlags |= 1;
        PATH_SetType15(pPath);
        sub_000000014026B2A0(pPath, pUnit, 0, 1);
        return 15;
    }
    return nType;
}
