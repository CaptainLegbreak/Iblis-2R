// Finds the unit with this id in bucket nBucket of a unit hash table; asserts that it has the expected type.
#include "D2Assert.h"

struct Unit_140067470
{
    int nUnitType;                          // 0x00
    int nClassId;                           // 0x04
    int nUnitId;                            // 0x08
    char _unk0x0C[0x14C];
    Unit_140067470* pListNext;              // 0x158
};

// 0x0000000140067470
Unit_140067470* sub_0000000140067470(Unit_140067470** ppTable, int nBucket, int nUnitId, int nUnitType)
{
    for (Unit_140067470* pUnit = ppTable[nBucket]; pUnit; pUnit = pUnit->pListNext)
    {
        if (pUnit->nUnitId == nUnitId)
        {
            if (pUnit->nUnitType == nUnitType)
                return pUnit;
            D2_ASSERT(false);
        }
    }
    return nullptr;
}
