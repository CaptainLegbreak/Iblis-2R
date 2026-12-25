#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_1401B7560
{
    char pad000[0x112];
    signed char nPetType;                   // 0x112
    char pad113[0x2EC - 0x113];
};
struct PetTypeRecord
{
    char pad00[0x08];
    int nGroup;                             // 0x08
    char pad0C[0xC8 - 0x0C];
};
struct D2DataTablesStrc
{
    char pad0000[0x12D8];
    PetTypeRecord* pPetTypeTxt;               // 0x12D8
    unsigned long long nPetTypeTxtRecordCount;           // 0x12E0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct Room_14006C8A0
{
    char pad00[0x08];
    unsigned int dwUnitId;                  // 0x08
};
struct Unit_14006C8A0
{
    int nType;                              // 0x000
    int nClassId;                           // 0x004
    int dwUnitId;                           // 0x008
    char pad00C[0x1BD - 0x00C];
    uint8_t nVersion;                       // 0x1BD
};
struct sub_0000000140C6D100_Link
{
    int n00;                                // 0x00
    int nType;                              // 0x04
    unsigned int dwUnitId;                  // 0x08
    unsigned int dwOwnerId;                 // 0x0C
    char pad10[0x20];
    sub_0000000140C6D100_Link* pNext;       // 0x30
};

Record_1401B7560* sub_0000000140067390(uint8_t nVersion, int nId);   // 0x0000000140067390
Room_14006C8A0* sub_000000014006C8A0(Unit_14006C8A0* pUnit);   // 0x000000014006C8A0
extern sub_0000000140C6D100_Link* g_0000000141DEAAD0;   // 0x0000000141DEAAD0
// The verified search, kept in the unit so that the compiler sees which registers it leaves alone, as the original's whole-program build did.
// 0x00000001400F5790
static __declspec(noinline) sub_0000000140C6D100_Link* sub_00000001400F5790(unsigned int dwUnitId)
{
    for (sub_0000000140C6D100_Link* pLink = g_0000000141DEAAD0; pLink; pLink = pLink->pNext)
    {
        if (pLink->dwUnitId == dwUnitId)
            return pLink;
    }
    return nullptr;
}

__forceinline uint8_t UNITS_GetVersion(const Unit_14006C8A0* pUnit) { if (!pUnit) return 0; return pUnit->nVersion; }
__forceinline int UNITS_GetId(const Unit_14006C8A0* pUnit) { int nId = -1; if (pUnit) nId = pUnit->dwUnitId; return nId; }

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
__forceinline int DATATBLS_GetPetTypeCount(uint8_t nVersion)
{
    return (int)DATATBLS_GetDataTables(nVersion)->nPetTypeTxtRecordCount;
}
__forceinline PetTypeRecord* DATATBLS_GetPetTypeRecord(uint8_t nVersion, int nIndex)
{
    D2DataTablesStrc* pTables = DATATBLS_GetDataTables(nVersion);
    if (nIndex >= 0 && (unsigned long long)nIndex < pTables->nPetTypeTxtRecordCount)
        return &pTables->pPetTypeTxt[nIndex];
    return nullptr;
}

// The type of a roster pet, or 0 when the unit isn't one.
__forceinline int ROSTER_GetPetType(unsigned int dwUnitId)
{
    sub_0000000140C6D100_Link* pPet = sub_00000001400F5790(dwUnitId);
    return pPet ? pPet->nType : 0;
}
// Whether a unit owns the pet and the pet has the given type, or one of the same group.
__forceinline bool ROSTER_IsPetOfType(Unit_14006C8A0* pUnit, unsigned int dwUnitId, int nPetType, bool bGroup)
{
    sub_0000000140C6D100_Link* pPet = sub_00000001400F5790(dwUnitId);
    if (!pPet)
        return false;
    if (pPet->dwOwnerId != UNITS_GetId(pUnit))
        return false;
    if (pPet->nType != nPetType)
    {
        if (bGroup)
        {
            PetTypeRecord* pWanted = DATATBLS_GetPetTypeRecord(UNITS_GetVersion(pUnit), nPetType);
            if (pWanted && pWanted->nGroup)
            {
                PetTypeRecord* pOwn = DATATBLS_GetPetTypeRecord(UNITS_GetVersion(pUnit), pPet->nType);
                if (pOwn && pOwn->nGroup == pWanted->nGroup)
                    return true;
            }
        }
        return false;
    }
    return true;
}

// Whether the skill's target is one of the unit's own pets, of the skill's type when the skill names one.
// 0x00000001401BD760
int sub_00000001401BD760(Unit_14006C8A0* pUnit, int nSkillId, int nSkillLevel)
{
    const uint8_t nVersion = UNITS_GetVersion(pUnit);
    Record_1401B7560* pSkillsTxtRecord = sub_0000000140067390(nVersion, nSkillId);
    if (!pSkillsTxtRecord)
        return 0;
    Room_14006C8A0* pTarget = sub_000000014006C8A0(pUnit);
    if (!pTarget)
        return 0;
    if (pSkillsTxtRecord->nPetType > 0 && pSkillsTxtRecord->nPetType < DATATBLS_GetPetTypeCount(nVersion))
    {
        if (!ROSTER_IsPetOfType(pUnit, pTarget->dwUnitId, pSkillsTxtRecord->nPetType, true))
            return 0;
    }
    else
    {
        const int nPetType = ROSTER_GetPetType(pTarget->dwUnitId);
        if (nPetType <= 0 || nPetType >= DATATBLS_GetPetTypeCount(nVersion))
            return 0;
    }
    return 1;
}
