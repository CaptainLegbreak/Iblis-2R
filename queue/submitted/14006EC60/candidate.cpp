#include "D2Assert.h"

struct Unit;
Unit* sub_000000014006E4F0(int nUnitId, int nUnitType);   // 0x000000014006E4F0
// iblis: differs this caller returns the unit the lookup finds; the other caller ignores the result
Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30

struct Unit_14006EC60
{
    char aUnk00[0xE8];
    int nTargetType;        // 0xE8
    int nTargetId;          // 0xEC
    char aUnkF0[0x38];
    unsigned int dwFlags;   // 0x128
};

// Returns the unit's target when its flag 0x400 is set: type 3 goes through the first lookup, the rest through the other.
// 0x000000014006EC60
Unit* sub_000000014006EC60(Unit_14006EC60* pUnit)
{
    D2_ASSERT(pUnit);
    if (pUnit->dwFlags & 0x400)
    {
        if (pUnit->nTargetType == 3)
            return sub_000000014006E4F0(pUnit->nTargetId, pUnit->nTargetType);
        return sub_000000014006DD30(pUnit->nTargetId, pUnit->nTargetType);
    }
    return nullptr;
}
