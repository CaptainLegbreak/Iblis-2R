#include "D2Assert.h"

struct Unit;
// the client's units: one hash table of 128 lists for each unit type
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}

// The unit's type-specific data, holding a cached pointer to its target unit and that unit's id and type.
struct UnitData_1400B2DC0
{
    char pad00[0x70];
    Unit* pTarget;                          // 0x70
    int nTargetType;                        // 0x78
    int nTargetId;                          // 0x7C
};

struct Unit_1400B2DC0
{
    int dwUnitType;                         // 0x00
    char pad04[0x34];
    UnitData_1400B2DC0* pUnitData;          // 0x38
};

// Drops the cached target pointer when the unit it names no longer resolves to it.
// 0x1400B2DC0
void sub_00000001400B2DC0(Unit_1400B2DC0* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    UnitData_1400B2DC0* pData = pUnit->pUnitData;
    D2_ASSERT(pData);
    if (pData->pTarget && CLIENT_FindUnit(pData->nTargetId, pData->nTargetType) != pData->pTarget)
        pData->pTarget = nullptr;
}
