#include "D2Assert.h"

// non-original: a loop that vanishes. It only changes how often the optimizer goes round, which decides which register holds the unit type.
static __forceinline int VanishingLoop(int n)
{
    int nSum = 0;
    for (int i = 0; i < n; ++i)
        nSum += i;
    return nSum;
}
struct D2ActiveRoomStrc;
#pragma pack(push, 1)
struct D2DynamicPathStrc
{
    unsigned short nXOffset;                // 0x000
    unsigned short nXPos;                   // 0x002
    unsigned short nYOffset;                // 0x004
    unsigned short nYPos;                   // 0x006
    char unk0x008[0x262 - 0x08];
    unsigned int dwPreviousX;               // 0x262: 16.16 fixed point
    unsigned int dwPreviousY;               // 0x266
};
#pragma pack(pop)
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[0x38 - 0x08];
    union
    {
        D2DynamicPathStrc* pPath;           // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x040[0x178 - 0x40];
    int cachedType;                         // 0x178
    int cachedKind;                         // 0x17C
    int width;                              // 0x180
    int height;                             // 0x184
    char unk0x188[4];
    bool bSaved;                           // 0x18C
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
int sub_0000000140237600(D2UnitStrc* pUnit);   // 0x0000000140237600
int sub_00000001402376B0(D2UnitStrc* pUnit);   // 0x00000001402376B0
int sub_000000014023BD00(int nX, int nY, int nSize, int nEndX, int nEndY, int nEndSize, D2ActiveRoomStrc* pRoom, int nMask);   // 0x000000014023BD00

__forceinline int UNITS_GetType(D2UnitStrc* pUnit) { return pUnit->dwUnitType; }
__forceinline bool UNITS_HasDynamicPath(D2UnitStrc* pUnit)
{
    return pUnit->dwUnitType == 0 || pUnit->dwUnitType == 1 || pUnit->dwUnitType == 3;
}
__forceinline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* ptUnit)
{
    const int nType = ptUnit->dwUnitType; D2_ASSERT(nType != 5);
    return ptUnit->pPath;
}
__forceinline unsigned short PATH_GetPreviousX(D2DynamicPathStrc* pPath)
{
    D2_ASSERT(pPath);
    return (unsigned short)(pPath->dwPreviousX >> 16);
}
__forceinline unsigned short PATH_GetPreviousY(D2DynamicPathStrc* pPath)
{
    D2_ASSERT(pPath);
    return (unsigned short)(pPath->dwPreviousY >> 16);
}
__forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    VanishingLoop(1);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->nXPos;
        return 0;
    }
}
__forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->nYPos;
        return 0;
    }
}
__forceinline int UNITS_GetUnitSizeX(D2UnitStrc* pUnit)
{
    if (pUnit->cachedType != pUnit->dwUnitType || pUnit->cachedKind != pUnit->dwClassId)
    {
        pUnit->cachedType = pUnit->dwUnitType; pUnit->cachedKind = pUnit->dwClassId;
        pUnit->width = sub_0000000140237600(pUnit);
        pUnit->height = sub_00000001402376B0(pUnit);
    }
    return pUnit->width;
}

// Whether nothing blocks the way between two units, seen from where they stood before.
// 0x000000014023C130
int sub_000000014023C130(D2UnitStrc* hUnit1, D2UnitStrc* hUnit2)
{
    D2_ASSERT(hUnit1);
    D2_ASSERT(hUnit2);
    if (!hUnit1->bSaved || !hUnit2->bSaved)
        return 1;
    const bool bDynamic1 = UNITS_HasDynamicPath(hUnit1);
    const bool bDynamic2 = UNITS_HasDynamicPath(hUnit2);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(hUnit1);
    if (!pRoom)
        return 0;
    const int nX1 = bDynamic1 ? PATH_GetPreviousX(UNITS_GetDynamicPath(hUnit1)) : UNITS_GetXPosition(hUnit1);
    const int nY1 = bDynamic1 ? PATH_GetPreviousY(UNITS_GetDynamicPath(hUnit1)) : UNITS_GetYPosition(hUnit1);
    const int nSize1 = UNITS_GetUnitSizeX(hUnit1);
    const int nX2 = bDynamic2 ? PATH_GetPreviousX(UNITS_GetDynamicPath(hUnit2)) : UNITS_GetXPosition(hUnit2);
    const int nY2 = bDynamic2 ? PATH_GetPreviousY(UNITS_GetDynamicPath(hUnit2)) : UNITS_GetYPosition(hUnit2);
    const int nSize2 = UNITS_GetUnitSizeX(hUnit2);
    return sub_000000014023BD00(nX1, nY1, nSize1, nX2, nY2, nSize2, pRoom, 2);
}
