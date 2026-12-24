#include "D2Assert.h"

struct Unit;
Unit* sub_0000000140067470(int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs this caller returns the unit the lookup finds; the other caller ignores the result
Unit* sub_0000000140067470(int nUnitId, int nUnitType);   // 0x0000000140067470

struct Unit_140067500
{
    char aUnk00[0xE8];
    int nTargetType;        // 0xE8
    int nTargetId;          // 0xEC
    char aUnkF0[0x38];
    unsigned int dwFlags;   // 0x128
};

// Returns the unit's target when its flag 0x400 is set: type 3 goes through the first lookup, the rest through the other.
// 0x0000000140067500
Unit* sub_0000000140067500(Unit_140067500* pUnit)
{
    D2_ASSERT(pUnit);
    if (pUnit->dwFlags & 0x400)
    {
        if (pUnit->nTargetType == 3)
            return sub_0000000140067470(pUnit->nTargetId, pUnit->nTargetType);
        return sub_0000000140067470(pUnit->nTargetId, pUnit->nTargetType);
    }
    return nullptr;
}
