#include "D2Assert.h"
struct Unit
{
    int dwUnitType;                         // 0x000
    char pad004[0x08 - 0x04];
    int id;                           // 0x008
    char pad00C[0x124 - 0x0C];
    unsigned int flags;                   // 0x124
};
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
struct Unit_140067700;
int sub_0000000140067580(Unit* pUnit);   // 0x0000000140067580
void CUNIT_RemoveServerSideUnit(int,int);   // 0x0000000140067750
void CUNIT_RemoveClientSideUnit(Unit_140067700** ppTable, int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067700
void sub_0000000140069B10(Unit_140067700* pUnit);   // 0x0000000140069B10

inline void RemoveClient(int nId, int nType) { CUNIT_RemoveClientSideUnit(reinterpret_cast<Unit_140067700**>(&g_0000000141DCF310[nType]), nId & 0x7F, nId, nType); }
inline int GetId(Unit* p) { return p ? p->id : -1; }
// Puts the unit in its table; one that is there under the same id goes first. Null when it can't be put there.
// 0x0000000140067DA0
Unit* sub_0000000140067DA0(Unit* pUnit)
{
    if (!sub_0000000140067580(pUnit))
    {
        Unit* pOld = CLIENT_FindUnit(pUnit->id, pUnit->dwUnitType);
        D2_ASSERT(pOld != pUnit);
        if (pOld)
        {
            const int nType = pOld->dwUnitType;
            if (pOld->flags & 0x200000)
                CUNIT_RemoveServerSideUnit(GetId(pOld), nType);
            else
            {
                const int nId = pOld->id;
                RemoveClient(nId, nType);
            }
            if (sub_0000000140067580(pUnit))
                return pUnit;
        }
        sub_0000000140069B10(reinterpret_cast<Unit_140067700*>(pUnit));
        pUnit = nullptr;
    }
    return pUnit;
}
