#include "D2Assert.h"
struct Unit_1400CA430;
struct Path_1400CA430
{
    char pad00[0x10];
    unsigned short nTargetX;                // 0x10
    unsigned short nTargetY;                // 0x12
    char pad14[0x48 - 0x14];
    unsigned int dwFlags;                   // 0x48
    char pad4C[4];
    int nType;                              // 0x50
    int nPreviousType;                      // 0x54
    char pad58[0x70 - 0x58];
    Unit_1400CA430* pTarget;                // 0x70
    int nTargetType;                        // 0x78
    int nTargetId;                          // 0x7C
    char pad80[0xC4 - 0x80];
    int nDirectionOffset;                   // 0xC4
};
struct Unit_1400CA430
{
    int dwType;                             // 0x00
    char pad04[0x08 - 0x04];
    int dwUnitId;                           // 0x08
    char pad0C[0x38 - 0x0C];
    Path_1400CA430* pPath;                  // 0x38
};
int sub_000000014026B2A0(Path_1400CA430* pPath, Unit_1400CA430* pUnit, int a3, int a4);   // 0x000000014026B2A0
// iblis: differs the path and unit of this unit
Unit_1400CA430* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
// iblis: differs the unit lookup as this unit's path sees its target

// Points the unit's path at a target unit (found by id and type): a type-17 path becomes a straight one first; then
// it starts the move.
// 0x00000001400CAC20
int sub_00000001400CAC20(Unit_1400CA430* pUnit, int nTargetType, int nTargetId)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwType != 5);
    Path_1400CA430* pPath = pUnit->pPath;
    Unit_1400CA430* pTarget = sub_000000014006DD30(nTargetId, nTargetType);
    pPath->pTarget = pTarget;
    if (pTarget)
    {
        pPath->nTargetType = pTarget->dwType;
        pPath->nTargetId = pTarget->dwUnitId;
        if (pPath->nType == 17)
        {
            pPath->dwFlags &= 0xFFFA19FF;
            pPath->dwFlags |= 0x21900;
            pPath->nType = 7;
            pPath->nDirectionOffset = 0;
            D2_ASSERT(pPath->nPreviousType != 11);
            D2_ASSERT(pPath->nPreviousType != 8);
        }
        return sub_000000014026B2A0(pPath, pUnit, 0, 1);
    }
    return 0;
}
