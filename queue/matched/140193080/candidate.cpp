#include "D2Assert.h"

struct Registry_140244490;
Registry_140244490* sub_0000000140244490();   // 0x0000000140244490
void sub_000000014006E4A0(char* pTarget, const void* pEvent);   // 0x000000014006E4A0

struct Path_140193080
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

struct Unit_140193080
{
    short* pType;                           // 0x00
    char unk08[0x14 - 0x08];
    int nState;                             // 0x14
};

// Posted to the listeners at registry +0x288 when a path is moved.
struct PathEvent_140193080
{
    Path_140193080* pPath;                  // 0x00
    int nUnitType;                          // 0x08
    int nCount;                             // 0x0C
    int nKind;                              // 0x10
    bool bFlag;                             // 0x14
};

// Moves the path to (nX, nY) in whole cells, keeping the x fraction, and posts a path event for the unit.
// 0x0000000140193080
void sub_0000000140193080(Path_140193080* pPath, Unit_140193080* pUnit, int nX, int nY)
{
    D2_ASSERT(pUnit);
    pUnit->nState = 0;
    D2_ASSERT(pPath);
    pPath->dwPrecisionX = pPath->nFractionX + (nX << 8);
    pPath->dwTargetX = pPath->dwPrecisionX;
    pPath->dwPrecisionY = nY << 8;
    PathEvent_140193080 tEvent;
    tEvent.bFlag = false;
    tEvent.pPath = pPath;
    tEvent.nUnitType = *pUnit->pType;
    tEvent.nCount = 1;
    tEvent.nKind = 8;
    sub_000000014006E4A0((char*)sub_0000000140244490() + 0x288, &tEvent);
}
