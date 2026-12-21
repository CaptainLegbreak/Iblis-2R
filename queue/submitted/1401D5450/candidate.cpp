#include "D2Assert.h"

struct Registry_14028B4C0;
Registry_14028B4C0* sub_000000014028B4C0();   // 0x000000014028B4C0
void sub_00000001400780C0(char* pTarget, const void* pEvent);   // 0x00000001400780C0

struct Path_1401D5450
{
    char unk00[0x4C];
    union
    {
        unsigned int dwPrecisionX;          // 0x4C, 16.8 fixed point
        unsigned char nFractionX;
    };
    unsigned int dwTargetX;                 // 0x50
    char unk54[0x64 - 0x54];
    unsigned int dwPrecisionY;              // 0x64
};

struct Unit_1401D5450
{
    short* pType;                           // 0x00
    char unk08[0x14 - 0x08];
    int nState;                             // 0x14
};

// Posted to the listeners at registry +0x288 when a path is moved.
struct PathEvent_1401D5450
{
    Path_1401D5450* pPath;                  // 0x00
    int nUnitType;                          // 0x08
    int nCount;                             // 0x0C
    int nKind;                              // 0x10
    bool bFlag;                             // 0x14
};

// Moves the path to (nX, nY) in whole cells, keeping the x fraction, and posts a path event for the unit.
// 0x00000001401D5450
void sub_00000001401D5450(Path_1401D5450* pPath, Unit_1401D5450* pUnit, int nX, int nY)
{
    D2_ASSERT(pUnit);
    pUnit->nState = 0;
    D2_ASSERT(pPath);
    pPath->dwPrecisionX = pPath->nFractionX + (nX << 8);
    pPath->dwTargetX = pPath->dwPrecisionX;
    pPath->dwPrecisionY = nY << 8;
    PathEvent_1401D5450 tEvent;
    tEvent.bFlag = false;
    tEvent.pPath = pPath;
    tEvent.nUnitType = *pUnit->pType;
    tEvent.nCount = 1;
    tEvent.nKind = 8;
    sub_00000001400780C0((char*)sub_000000014028B4C0() + 0x288, &tEvent);
}
