// Starts a unit moving on path type 10: records the path's +0x10 coordinate and the target 666 on the unit, sets the
// path type, and gives it a step distance from the missile's range (at most 77), then updates the path.
#include "D2Assert.h"
#include <algorithm>
struct Path_140295330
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
struct MissileData_140295330
{
    char gap00[0x10];
    short nRange;                           // 0x10
};
struct Unit_140295330
{
    int nUnitType;                          // 0x00
    char gap04[0xC];
    MissileData_140295330* pMissileData;    // 0x10
    char gap18[0x10];
    int nTargetX;                           // 0x28
    int nTargetY;                           // 0x2C
    char gap30[8];
    Path_140295330* pPath;                  // 0x38
};
void sub_0000000140224420(Path_140295330* pPath, Unit_140295330* pUnit, int nArg3, int nArg4);   // 0x0000000140224420

inline unsigned char GetRange_140295330(Unit_140295330* pUnit)
{
    if (pUnit->nUnitType != 3 || !pUnit->pMissileData)
        return 0;
    int nRange = pUnit->pMissileData->nRange;
    if (nRange > 255)
        nRange = 255;
    return (unsigned char)nRange;
}

inline Path_140295330* DynamicPath_140295330(Unit_140295330* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->nUnitType != 5);
    return pUnit->pPath;
}

// 0x0000000140295330
void sub_0000000140295330(Unit_140295330* pUnit)
{
    if (!pUnit)
        return;
    unsigned char nRange = GetRange_140295330(pUnit);
    Path_140295330* pPath = DynamicPath_140295330(pUnit);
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
    sub_0000000140224420(pPath, pUnit, 0, 1);
}
