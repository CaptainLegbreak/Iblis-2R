#include "D2Assert.h"
#include <stdlib.h>
#pragma intrinsic(abs)

struct D2PathPointStrc
{
    unsigned short X;                       // 0x00
    unsigned short Y;                       // 0x02
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
};
struct Room_140263330;
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x000
    unsigned short wPosX;                   // 0x002
    unsigned short wOffsetY;                // 0x004
    unsigned short wPosY;                   // 0x006
    char pad008[0x30 - 0x08];
    int dwCurrentPointIdx;                  // 0x030
    int nUnk34;                             // 0x034: how many points the path has
    char pad038[0x40 - 0x38];
    D2UnitStrc* pUnit;                      // 0x040
    char pad048[0xC4 - 0x48];
    int nDirOffset;                               // 0x0C4
    D2PathPointStrc aPoints[123];           // 0x0C8
    union
    {
        int nPathPoints;                    // 0x2B4
        D2PathPointStrc tSavedTarget;       // 0x2B4
    };
    D2PathPointStrc aPathPoints[50];        // 0x2B8
    unsigned char nSavedStepsCount;         // 0x380
    bool bAvoidSteps;                       // 0x381
};
struct D2PathInfoStrc
{
    D2PathPointStrc tStartCoord;            // 0x00
    D2PathPointStrc tTargetCoord;           // 0x04
    Room_140263330* pStartRoom;             // 0x08
    char unk0x10[0x1C - 0x10];
    unsigned char nDistMax;                 // 0x1C
    int nField20;                           // 0x20: how many steps to try
    char unk0x24[0x30 - 0x24];
    int nCollisionPattern;                  // 0x30
    int nCollisionMask;                     // 0x34
    D2DynamicPathStrc* pDynamicPath;        // 0x38
};
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct Directions
{
    int a[3];                               // 0x00
    Directions() {}
};
struct Directions_14156FA70
{
    int a[3];                               // 0x00
};
extern const D2CoordStrc g_000000014156F7B0[];   // 0x000000014156F7B0
extern const Directions_14156FA70 g_000000014156FA70[];   // 0x000000014156FA70
extern const int g_0000000141640E90[64];   // 0x0000000141640E90

int sub_000000014025F6D0(D2PathInfoStrc* pPathInfo);   // 0x000000014025F6D0
// iblis: differs the same object under the name its other users give it
// non-original: noalias stands for what the link knew of the callees, that none keeps the address of a local
__declspec(noalias) bool sub_000000014028BCD0(D2PathPointStrc tFirst, D2PathPointStrc tSecond, D2PathPointStrc* pPoints, int nCount, D2PathPointStrc* pOut);   // 0x000000014028BCD0
__declspec(noalias) int sub_000000014028BF50(D2DynamicPathStrc* pPath, D2PathPointStrc tFrom, D2PathPointStrc* pTo);   // 0x000000014028BF50
// iblis: differs the same objects under the type names this unit uses
int sub_000000014028BAC0(D2PathPointStrc pPoint1, D2PathPointStrc pPoint2);   // 0x000000014028BAC0
int sub_0000000140264150(Room_140263330* pRoom, int nX, int nY, int nMode, int nMask);   // 0x0000000140264150
bool sub_000000014028C180(D2PathPointStrc tPoint, int nPathPoints, D2PathPointStrc* pPathPoints, int nSavedSteps);   // 0x000000014028C180

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwUnitType : 6;
}

// Picks the first of up to three directions in which a step from a point is free; the third, the way around, only counts
// first when the path's last steps came that way.
// 0x000000014025F480
static __declspec(noinline) int sub_000000014025F480(D2PathInfoStrc* pPathInfo, D2PathPointStrc tPoint, int* pDirections, int* pnDirection)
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


#define PATH_AreEqual(a, b) ((a).X == (b).X && (a).Y == (b).Y)
inline int PATH_CheckToPoint(D2DynamicPathStrc* pPath, D2PathPointStrc* pTo)
{
    D2PathPointStrc tAt;
    tAt.X = pPath->wPosX;
    tAt.Y = pPath->wPosY;
    return sub_000000014028BF50(pPath, tAt, pTo);
}
inline int PATH_GetDistance(D2PathPointStrc a, D2PathPointStrc b)
{
    const int nDiffX = abs(a.X - b.X);
    const int nDiffY = abs(a.Y - b.Y);
    if (nDiffX < 8 && nDiffY < 8)
    {
        int nDistance = g_0000000141640E90[nDiffX + 8 * nDiffY];
        if (nDistance < 0)
            return 0;
        ++nDistance;
        return nDistance;
    }
    if (nDiffX > nDiffY)
        return nDiffY + 2 * nDiffX;
    return nDiffX + 2 * nDiffY;
}
inline void PATH_GetDirections(D2PathPointStrc a, D2PathPointStrc b, int* pDirections)
{
    const int nIndex = sub_000000014028BAC0(a, b);
    pDirections[0] = g_000000014156FA70[nIndex].a[0];
    pDirections[1] = g_000000014156FA70[nIndex].a[1];
    pDirections[2] = g_000000014156FA70[nIndex].a[2];
}

// Plans a path straight towards the target: around the last saved steps, then in a line, then step by step.
// 0x000000014025F8A0
int sub_000000014025F8A0(D2PathInfoStrc* pPathInfo)
{
    D2DynamicPathStrc* pDynamicPath = pPathInfo->pDynamicPath;
    pDynamicPath->dwCurrentPointIdx = 0;
    pDynamicPath->nUnk34 = 0;
    if (pDynamicPath->nDirOffset)
        return sub_000000014025F6D0(pPathInfo);

    D2PathPointStrc tTarget = pPathInfo->tTargetCoord;
    D2PathPointStrc tCurrent = pPathInfo->tStartCoord;
    pDynamicPath->aPoints[0] = tTarget;
    D2PathPointStrc tFound;
    if (pDynamicPath->bAvoidSteps && pDynamicPath->nSavedStepsCount > 0
        && !PATH_AreEqual(tCurrent, pDynamicPath->tSavedTarget)
        && sub_000000014028BCD0(tCurrent, pDynamicPath->tSavedTarget, pDynamicPath->aPathPoints, pDynamicPath->nSavedStepsCount, &tFound)
        && (PATH_CheckToPoint(pDynamicPath, &tFound) || !PATH_AreEqual(tCurrent, tFound)))
    {
        tCurrent = tFound;
        pDynamicPath->aPoints[pDynamicPath->nUnk34] = tFound;
        ++pDynamicPath->nUnk34;
        if (PATH_AreEqual(tFound, tTarget))
            return pDynamicPath->nUnk34;
    }

    if (sub_000000014028BF50(pDynamicPath, tCurrent, &tTarget))
    {
        pDynamicPath->aPoints[pDynamicPath->nUnk34] = tTarget;
        ++pDynamicPath->nUnk34;
        return pDynamicPath->nUnk34;
    }
    if (PATH_GetDistance(tTarget, pPathInfo->tTargetCoord) <= pPathInfo->nDistMax)
    {
        pDynamicPath->aPoints[pDynamicPath->nUnk34] = tTarget;
        ++pDynamicPath->nUnk34;
        return pDynamicPath->nUnk34;
    }
    if (!PATH_AreEqual(tCurrent, tTarget))
    {
        pDynamicPath->aPoints[pDynamicPath->nUnk34] = tTarget;
        ++pDynamicPath->nUnk34;
        tCurrent = tTarget;
    }

    int nLastDirection = 0xFF;
    int nPoints = pDynamicPath->nUnk34;
    const int nMaxSteps = pPathInfo->nField20;
    int bAdded = 0;
    tTarget = pPathInfo->tTargetCoord;
    int i;
    for (i = 0; i < nMaxSteps; ++i)
    {
        if (PATH_AreEqual(tCurrent, tTarget))
            break;
        bAdded = 0;
        int aDirections[3];
        PATH_GetDirections(tCurrent, tTarget, aDirections);
        int nDirection;
        if (!sub_000000014025F480(pPathInfo, tCurrent, aDirections, &nDirection))
            break;
        if (((nDirection + 4) & 7) == nLastDirection)
            break;
        D2PathPointStrc tPrevious = tCurrent;
        tCurrent.X += g_000000014156F7B0[nDirection].nX;
        tCurrent.Y += g_000000014156F7B0[nDirection].nY;
        if (nDirection != nLastDirection)
        {
            if (!PATH_AreEqual(tPrevious, pPathInfo->tStartCoord))
                pDynamicPath->aPoints[nPoints++] = tPrevious;
            bAdded = 1;
        }
        nLastDirection = nDirection;
    }
    if (!bAdded && i)
        pDynamicPath->aPoints[nPoints++] = tCurrent;
    pDynamicPath->nUnk34 = nPoints;
    return pDynamicPath->nUnk34;
}
