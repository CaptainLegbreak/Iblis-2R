#include "D2Assert.h"
struct Unit
{
    int dwUnitType;                         // 0x000
    int nClassId;                           // 0x004
    unsigned int id;                        // 0x008
    char pad00C[0x118];
    unsigned int flags;                     // 0x124
    char pad128[0x30];
    Unit* pListNext;                      // 0x158
};
struct UnitHashTable_140067470
{
    Unit* apFirst[128];                    // 0x000
};
struct Unit_140067700;
Unit_140067700* sub_0000000140067470(Unit_140067700** ppTable, int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
extern UnitHashTable_140067470 g_0000000141DD0B10[];   // 0x0000000141DD0B10
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
inline Unit_140067700* Find_140067580(UnitHashTable_140067470* pTables, int nUnitId, int nUnitType)
{
    return sub_0000000140067470(reinterpret_cast<Unit_140067700**>(pTables[nUnitType].apFirst), nUnitId & 0x7F, nUnitId, nUnitType);
}
inline int IsOwn_140067580(Unit* pUnit) { if (!pUnit) return 0; return (pUnit->flags & 0x200000) != 0; }
inline Unit_140067700* FindOwn_140067580(int nUnitId, int nUnitType) { return Find_140067580(g_0000000141DD0B10, nUnitId, nUnitType); }
inline Unit_140067700* FindOther_140067580(int nUnitId, int nUnitType) { return Find_140067580(g_0000000141DCF310, nUnitId, nUnitType); }

// Puts a unit into the hash table of its type, sorted by id; 0 when one with its id is there.
// 0x0000000140067580
int sub_0000000140067580(Unit* pUnit)
{
    if (IsOwn_140067580(pUnit) == 1)
    {
        if (FindOwn_140067580(pUnit->id, pUnit->dwUnitType))
            return 0;
        D2_ASSERT(!FindOwn_140067580(pUnit->id, pUnit->dwUnitType));
    }
    else
    {
        if (FindOther_140067580(pUnit->id, pUnit->dwUnitType))
            return 0;
        D2_ASSERT(!FindOther_140067580(pUnit->id, pUnit->dwUnitType));
    }
    Unit** ppBuckets;
    int nBucket;
    if (IsOwn_140067580(pUnit) == 1)
    {
        nBucket = pUnit->id & 0x7F;
        ppBuckets = g_0000000141DD0B10[pUnit->dwUnitType].apFirst;
    }
    else
    {
        nBucket = pUnit->id & 0x7F;
        ppBuckets = g_0000000141DCF310[pUnit->dwUnitType].apFirst;
    }
    const unsigned int nId = pUnit->id;
    Unit** ppFirst = &ppBuckets[nBucket];
    Unit* pPrevious = nullptr;
    Unit* pNext = *ppFirst;
    while (pNext && pNext->id > nId)
    {
        pPrevious = pNext;
        pNext = pNext->pListNext;
    }
    pUnit->pListNext = pNext;
    if (pPrevious)
        pPrevious->pListNext = pUnit;
    else
        *ppFirst = pUnit;
    return 1;
}
