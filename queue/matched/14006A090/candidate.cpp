#include "D2Assert.h"
struct Unit
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                           // 0x008
    char pad00C[0x158 - 0x0C];
    Unit* pListNext;                        // 0x158
    char pad160[0x1BD - 0x160];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DD0B10[];   // 0x0000000141DD0B10
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* CLIENT_FindServerUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DD0B10[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
struct D2TxtRecord_0000000140254330
{
    char pad000[0x15F];
    unsigned char nClientFn;                // 0x15F
};
D2TxtRecord_0000000140254330* sub_0000000140254330(unsigned char nVersion, unsigned int nClassId);   // 0x0000000140254330
void UNITMODE_UpdateUnit(Unit* pUnit);   // 0x00000001400B3CB0
void sub_0000000140114090(Unit* pUnit);   // 0x0000000140114090
typedef void (*ObjectFn_14006A090)(Unit* pUnit);
extern const ObjectFn_14006A090 g_0000000141569BF0[];   // 0x0000000141569BF0

inline void UpdateObject_14006A090(Unit* pUnit)
{
    const unsigned char nFn = sub_0000000140254330(pUnit->nItemsTxtVersion, pUnit->dwClassId)->nClientFn;
    D2_ASSERT(nFn < 0x13);
    if (nFn)
        g_0000000141569BF0[nFn](pUnit);
}

// Draws every unit of one table, then runs the monsters' and objects' own functions on those that are still there.
// 0x000000014006A090
void sub_000000014006A090(UnitHashTable_140067470* pTable)
{
    for (long long i = 0; i < 128; ++i)
    {
        Unit* pUnit = static_cast<Unit*>(pTable->apFirst[i]);
        while (pUnit)
        {
            Unit* pNext = pUnit->pListNext;
            const int nUnitId = pUnit->id;
            const int nUnitType = pUnit->dwUnitType;
            UNITMODE_UpdateUnit(pUnit);
            Unit* pFound = CLIENT_FindServerUnit(nUnitId, nUnitType);
            if (pFound)
            {
                if (pFound->dwUnitType == 1)
                    sub_0000000140114090(pFound);
                else if (pFound->dwUnitType == 2)
                    UpdateObject_14006A090(pFound);
            }
            pUnit = pNext;
        }
    }
}
