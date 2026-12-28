#include "D2Assert.h"
struct Unit
{
    int dwUnitType;                         // 0x000
    int nClassId;                           // 0x004
    unsigned int id;                        // 0x008
    char pad00C[0x118];
    unsigned int flags;                     // 0x124
    char pad128[0x30];
    Unit* pNextInHash;                      // 0x158
};
struct UnitHashTable_140067470
{
    Unit* aBuckets[128];                    // 0x000
};
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
extern UnitHashTable_140067470 g_0000000141DD0B10[];   // 0x0000000141DD0B10
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
inline Unit* Find_140067580(UnitHashTable_140067470* pTables, int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&pTables[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
inline bool IsOwn_140067580(Unit* pUnit) { return pUnit && (pUnit->flags & 0x200000); }

// Puts a unit into the hash table of its type, sorted by id; 0 when one with its id is there.
// 0x0000000140067580
int sub_0000000140067580(Unit* pUnit)
{
    const int nUnitId = pUnit->id;
    if (!IsOwn_140067580(pUnit))
    {
        if (Find_140067580(g_0000000141DCF310, nUnitId, pUnit->dwUnitType))
            return 0;
        D2_ASSERT(!Find_140067580(g_0000000141DCF310, pUnit->id, pUnit->dwUnitType));
    }
    else
    {
        if (Find_140067580(g_0000000141DD0B10, nUnitId, pUnit->dwUnitType))
            return 0;
        D2_ASSERT(!Find_140067580(g_0000000141DD0B10, pUnit->id, pUnit->dwUnitType));
    }
    const unsigned int nId = pUnit->id;
    UnitHashTable_140067470* pTables = (pUnit->flags & 0x200000) ? g_0000000141DD0B10 : g_0000000141DCF310;
    Unit** ppFirst = &pTables[pUnit->dwUnitType].aBuckets[nId & 0x7F];
    Unit* pPrevious = nullptr;
    Unit* pNext = *ppFirst;
    while (pNext && pNext->id > nId)
    {
        pPrevious = pNext;
        pNext = pNext->pNextInHash;
    }
    pUnit->pNextInHash = pNext;
    if (pPrevious)
        pPrevious->pNextInHash = pUnit;
    else
        *ppFirst = pUnit;
    return 1;
}
