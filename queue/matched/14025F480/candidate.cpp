#include "D2Assert.h"

struct D2PathPointStrc
{
    unsigned short X;                       // 0x00
    unsigned short Y;                       // 0x02
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
};
struct D2DynamicPathStrc
{
    char pad000[0x40];
    D2UnitStrc* pUnit;                      // 0x040
    char pad048[0x2B4 - 0x48];
    int nPathPoints;                        // 0x2B4
    D2PathPointStrc aPathPoints[50];        // 0x2B8
    unsigned char nSavedStepsCount;         // 0x380
    bool bAvoidSteps;                       // 0x381
};
struct Room_140263330;
struct D2PathInfoStrc
{
    char unk0x00[8];
    Room_140263330* pStartRoom;             // 0x08
    char unk0x10[0x20];
    int nCollisionPattern;                  // 0x30
    int nCollisionMask;                     // 0x34
    D2DynamicPathStrc* pDynamicPath;        // 0x38
};
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
extern const D2CoordStrc g_000000014156F7B0[];   // 0x000000014156F7B0

int sub_0000000140264150(Room_140263330* pRoom, int nX, int nY, int nMode, int nMask);   // 0x0000000140264150
bool sub_000000014028C180(D2PathPointStrc tPoint, int nPathPoints, D2PathPointStrc* pPathPoints, int nSavedSteps);   // 0x000000014028C180

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwUnitType : 6;
}

// Picks the first of up to three directions in which a step from a point is free; the third, the way around, only counts
// first when the path's last steps came that way.
// 0x000000014025F480
int sub_000000014025F480(D2PathInfoStrc* pPathInfo, D2PathPointStrc tPoint, int* pDirections, int* pnDirection)
{
    D2_ASSERT(UNITS_GetUnitType(pPathInfo->pDynamicPath->pUnit) == 0 || UNITS_GetUnitType(pPathInfo->pDynamicPath->pUnit) == 1);
    D2DynamicPathStrc* pDynamicPath = pPathInfo->pDynamicPath;
    Room_140263330* pRoom = pPathInfo->pStartRoom;
    const int nPattern = pPathInfo->nCollisionPattern;
    const int nMask = pPathInfo->nCollisionMask;
    const int nX = (unsigned short)(tPoint.X + g_000000014156F7B0[pDirections[0]].nX);
    const int nY = (unsigned short)(tPoint.Y + g_000000014156F7B0[pDirections[0]].nY);
    if (!sub_0000000140264150(pRoom, nX, nY, nPattern, nMask))
    {
        *pnDirection = pDirections[0];
        return 1;
    }
    bool bBlocked = false;
    if (pDirections[2] != 0xFF && pDynamicPath->bAvoidSteps && pDynamicPath->nSavedStepsCount > 0)
    {
        const unsigned short wX = tPoint.X + g_000000014156F7B0[pDirections[2]].nX;
        const unsigned short wY = tPoint.Y + g_000000014156F7B0[pDirections[2]].nY;
        D2PathPointStrc tNew;
        tNew.X = wX;
        tNew.Y = wY;
        if (sub_000000014028C180(tNew, pDynamicPath->nPathPoints, pDynamicPath->aPathPoints, pDynamicPath->nSavedStepsCount))
        {
            if (!sub_0000000140264150(pRoom, wX, wY, nPattern, nMask))
            {
                *pnDirection = pDirections[2];
                return 1;
            }
            bBlocked = true;
        }
    }
    const int nX1 = (unsigned short)(tPoint.X + g_000000014156F7B0[pDirections[1]].nX);
    const int nY1 = (unsigned short)(tPoint.Y + g_000000014156F7B0[pDirections[1]].nY);
    if (!sub_0000000140264150(pRoom, nX1, nY1, nPattern, nMask))
    {
        *pnDirection = pDirections[1];
        return 1;
    }
    if (!bBlocked)
    {
        D2_ASSERT(pDirections[2] != 0xFF);
        const int nX2 = (unsigned short)(tPoint.X + g_000000014156F7B0[pDirections[2]].nX);
        const int nY2 = (unsigned short)(tPoint.Y + g_000000014156F7B0[pDirections[2]].nY);
        if (!sub_0000000140264150(pRoom, nX2, nY2, nPattern, nMask))
        {
            *pnDirection = pDirections[2];
            return 1;
        }
    }
    return 0;
}
