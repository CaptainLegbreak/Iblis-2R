#include "D2Assert.h"

struct Unit;
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* GetUnit_140067470(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
// The second set of tables, which holds the units that the client makes for itself.
inline Unit* GetOtherUnit_140067470(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType + 6], nUnitId & 0x7F, nUnitId, nUnitType);
}
// iblis: differs this caller returns the unit the lookup finds; the other caller ignores the result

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
            return GetOtherUnit_140067470(pUnit->nTargetId, pUnit->nTargetType);
        return GetUnit_140067470(pUnit->nTargetId, pUnit->nTargetType);
    }
    return nullptr;
}
