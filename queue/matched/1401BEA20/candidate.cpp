#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_1401B7560
{
    char pad000[0x112];
    signed char nPetType;                   // 0x112
    char pad113[0x19C - 0x113];
    int nRangeCalc;                         // 0x19C
    char pad1A0[0x2EC - 0x1A0];
};
struct D2DataTablesStrc
{
    char pad0000[0x12E0];
    unsigned long long nPetTypeTxtRecordCount;           // 0x12E0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct Unit
{
    int nType;                              // 0x000
    int nClassId;                           // 0x004
    int id;                                 // 0x008
    char pad00C[0x1BD - 0x00C];
    uint8_t nVersion;                       // 0x1BD
};
struct Object_1401B5340;
struct sub_0000000140C6D100_Link
{
    int n00;                                // 0x00
    int nType;                              // 0x04
    unsigned int dwUnitId;                  // 0x08
    unsigned int dwOwnerId;                 // 0x0C
    char pad10[0x20];
    sub_0000000140C6D100_Link* pNext;       // 0x30
};
struct UnitHashTable_140067470;
struct Aura_1401BEA20
{
    int nLevel = 0;                          // 0x00
    int nSkill = 0;                          // 0x04
    int nValue = 0;                          // 0x08
};

Record_1401B7560* sub_0000000140067390(uint8_t nVersion, int nId);   // 0x0000000140067390
int sub_000000014028D240(uint8_t nVersion, Object_1401B5340* pUnit, int nCalc, int nSkill, int nLevel);   // 0x000000014028D240
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs this unit declares it on its own view of the same types
void sub_00000001401BE5D0(Unit* pOwner, Unit* pPet, void* pArg);   // 0x00000001401BE5D0
void sub_00000001400F5CB0(Unit* pOwner, void (*pfn)(Unit*, Unit*, void*), void* pArg, int nPetType, bool bSameGroup);   // 0x00000001400F5CB0
extern sub_0000000140C6D100_Link* g_0000000141DEAAD0;   // 0x0000000141DEAAD0
extern UnitHashTable_140067470 g_0000000141DCF710;   // 0x0000000141DCF710

static __forceinline uint8_t UNITS_GetVersion(const Unit* pUnit) { if (!pUnit) return 0; return pUnit->nVersion; }
static __forceinline int UNITS_GetId(const Unit* pUnit) { int nId = -1; if (pUnit) nId = pUnit->id; return nId; }
static __forceinline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
// Calls back for every pet of the unit.
static __forceinline void ROSTER_ForEachPet(Unit* pOwner, void (*pfn)(Unit*, Unit*, void*), void* pArg)
{
    sub_0000000140C6D100_Link* pLink = g_0000000141DEAAD0;
    const unsigned int dwOwnerId = UNITS_GetId(pOwner);
    for (sub_0000000140C6D100_Link* pNext; pLink; pLink = pNext)
    {
        pNext = pLink->pNext;
        if (pLink->dwOwnerId == dwOwnerId)
        {
            const unsigned int dwUnitId = pLink->dwUnitId;
            if (Unit* pPet = sub_0000000140067470(&g_0000000141DCF710, dwUnitId & 0x7F, dwUnitId, 1))
                pfn(pOwner, pPet, pArg);
        }
    }
}

// Applies a skill to the unit's pets: to those of the skill's pet type, or to all of them.
// 0x00000001401BEA20
int sub_00000001401BEA20(Unit* pUnit, int nSkill, int nLevel)
{
    const uint8_t nVersion = UNITS_GetVersion(pUnit);
    Record_1401B7560* const pRecord = sub_0000000140067390(nVersion, nSkill);
    if (!pRecord)
        return 0;
    Aura_1401BEA20 tAura;
    tAura.nLevel = nLevel;
    tAura.nSkill = nSkill;
    tAura.nValue = sub_000000014028D240(nVersion, reinterpret_cast<Object_1401B5340*>(pUnit), pRecord->nRangeCalc, nSkill, nLevel);
    const int nPetType = pRecord->nPetType;
    if (nPetType > 0 && nPetType < (int)DATATBLS_GetDataTables(nVersion)->nPetTypeTxtRecordCount)
        sub_00000001400F5CB0(pUnit, sub_00000001401BE5D0, &tAura, nPetType, true);
    else
        ROSTER_ForEachPet(pUnit, sub_00000001401BE5D0, &tAura);
    return 1;
}
