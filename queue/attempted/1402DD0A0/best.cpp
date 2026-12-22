// Starts a unit moving on path type 10: records the path's +0x10 coordinate and the target 666 on the unit, sets the
// path type, and gives it a step distance from the missile's range (at most 77), then updates the path.
#include "D2Assert.h"
#include <algorithm>
struct Path_1402DD0A0
{
    char gap00[0x10];
    unsigned short wX;                      // 0x10
    char gap12[0x36];
    unsigned int dwFlags;                   // 0x48
    char gap4C[4];
    int nType;                              // 0x50
    int nPreviousType;                      // 0x54
    char gap58[0x64];
    unsigned char nDistance;                // 0xBC
    unsigned char nStepDistance;            // 0xBD
    char gapBE[6];
    int nDirection;                         // 0xC4
};
struct MissileData_1402DD0A0
{
    char gap00[0x10];
    short nRange;                           // 0x10
};
struct Unit_1402DD0A0
{
    int nUnitType;                          // 0x00
    char gap04[0xC];
    MissileData_1402DD0A0* pMissileData;    // 0x10
    char gap18[0x10];
    int nTargetX;                           // 0x28
    int nTargetY;                           // 0x2C
    char gap30[8];
    Path_1402DD0A0* pPath;                  // 0x38
};
void sub_000000014026B2A0(Path_1402DD0A0* pPath, Unit_1402DD0A0* pUnit, int nArg3, int nArg4);   // 0x000000014026B2A0

inline unsigned char GetRange_1402DD0A0(Unit_1402DD0A0* pUnit)
{
    if (pUnit->nUnitType != 3 || !pUnit->pMissileData)
        return 0;
    int nRange = pUnit->pMissileData->nRange;
    if (nRange > 255)
        nRange = 255;
    return (unsigned char)nRange;
}

inline Path_1402DD0A0* DynamicPath_1402DD0A0(Unit_1402DD0A0* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->nUnitType != 5);
    return pUnit->pPath;
}

// 0x00000001402DD0A0
void sub_00000001402DD0A0(Unit_1402DD0A0* pUnit)
{
    if (!pUnit)
        return;
    unsigned char nRange = GetRange_1402DD0A0(pUnit);
    Path_1402DD0A0* pPath = DynamicPath_1402DD0A0(pUnit);
    pUnit->nTargetX = pPath->wX;
    pUnit->nTargetY = 666;
    pPath->dwFlags = (pPath->dwFlags & 0xFFFE00FF) | 0x60000;
    pPath->nType = 10;
    pPath->nDirection = 0;
    D2_ASSERT(pPath->nPreviousType != 11);
    D2_ASSERT(pPath->nPreviousType != 8);
    unsigned char nDistance = nRange >= 77 ? 77 : nRange;
    pPath->nStepDistance = nDistance;
    pPath->nDistance = nDistance;
    sub_000000014026B2A0(pPath, pUnit, 0, 1);
}
