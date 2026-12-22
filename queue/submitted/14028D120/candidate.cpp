#include "D2Assert.h"

struct Path_14028D120
{
    char pad00[0x10];
    int nStaticX;                           // 0x10
    char pad14[0x18 - 0x14];
    int nPrevX;                             // 0x18
    char pad1C[0x30 - 0x1C];
    int nStepsDone;                         // 0x30
    char pad34[0x48 - 0x34];
    unsigned int dwFlags;                   // 0x48
    char pad4C[0x50 - 0x4C];
    int nPathType;                          // 0x50
    char pad54[0xC0 - 0x54];
    unsigned char nStepsLeft;               // 0xC0
};

struct Unit_14028D120
{
    int dwUnitType;                         // 0x00
    char pad04[0x38 - 0x04];
    Path_14028D120* pPath;                  // 0x38
    char pad40[0x124 - 0x40];
    unsigned int dwFlagEx;                  // 0x124
};

void sub_00000001402AA2B0(Unit_14028D120* pUnit);   // 0x00000001402AA2B0
// iblis: differs local unit struct with only the members this function reads
int sub_000000014026B2A0(Path_14028D120* pPath, Unit_14028D120* pUnit, int nUnk, int bUnk);   // 0x000000014026B2A0
// iblis: differs the original tests eax after this call, so it returns a result; local path and unit structs

// Restarts a unit's path after a step: unless the path already allows it (flag 0x10), the unit is updated and the
// remaining step count reduced by those done; a path of type 2, 13 or 15 is switched to 13 (bAlt) or back to 2,
// falling back to 15 when that fails; then the path is rebuilt.
// 0x000000014028D120
int sub_000000014028D120(Unit_14028D120* pUnit, int bAlt)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    Path_14028D120* pPath = pUnit->pPath;
    if (!pPath)
        return 0;
    if (!(pPath->dwFlags & 0x10))
    {
        if (pUnit->dwUnitType == 1 && !pPath->nStepsLeft)
            return 0;
        sub_00000001402AA2B0(pUnit);
        pUnit->dwFlagEx |= 1;
        int nLeft = pPath->nStepsLeft - pPath->nStepsDone;
        if (nLeft < 0)
            pPath->nStepsLeft = 0;
        else
            pPath->nStepsLeft = nLeft > 0xFF ? 0xFF : (unsigned char)nLeft;
    }
    int nType = pPath->nPathType;
    if (nType == 2 || nType == 13 || nType == 15)
    {
        if (bAlt)
        {
            pPath->nPathType = 13;
        }
        else
        {
            pPath->nStaticX = pPath->nPrevX;
            pPath->nPathType = 2;
        }
        int nResult = sub_000000014026B2A0(pPath, pUnit, 0, 1);
        if (nResult)
            return nResult;
        pPath->nPathType = 15;
    }
    return sub_000000014026B2A0(pPath, pUnit, 0, 1);
}
