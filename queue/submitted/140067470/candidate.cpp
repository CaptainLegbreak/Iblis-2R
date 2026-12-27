#include "D2Assert.h"

struct Unit_140067700
{
    int nUnitType;                          // 0x00
    char _unk0x04[0x4];
    int nUnitId;                            // 0x08
    char _unk0x0C[0x14C];
    Unit_140067700* pListNext;              // 0x158
};

// Finds the unit with this id in one bucket of the unit table; its type has to be the asked one.
// 0x0000000140067470
Unit_140067700* sub_0000000140067470(Unit_140067700** ppTable, int nBucket, int nUnitId, int nUnitType)
{
    Unit_140067700* pUnit = ppTable[nBucket];
    while (pUnit)
    {
        if (pUnit->nUnitId == nUnitId)
        {
            D2_ASSERT(pUnit->nUnitType == nUnitType);
            return pUnit;
        }
        Unit_140067700* pNext = pUnit->pListNext;
        pUnit = pNext;
        if (!pNext)
            break;
    }
    return nullptr;
}
