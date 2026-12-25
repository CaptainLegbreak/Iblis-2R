#include "D2Assert.h"
struct Unit
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char pad00C[0x1BD - 0x0C];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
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
struct PetType_1400F5CB0
{
    char pad00[8];
    int nGroup;                             // 0x08
    char pad0C[0xC8 - 0x0C];
};
struct D2DataTablesStrc
{
    char pad0000[0x12D8];
    PetType_1400F5CB0* pPetTypeTxt;        // 0x12D8
    unsigned long long nPetTypes12E0;       // 0x12E0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct sub_0000000140C6D100_Link
{
    char _unk0x00[0x4];
    int nType;                              // 0x04
    int dwUnitId;                           // 0x08
    int dwOwnerId;                          // 0x0C
    char _unk0x10[0x0C];
    int nLife;                              // 0x1C
    char _unk0x20[0x10];
    sub_0000000140C6D100_Link* pNext;       // 0x30
};
extern sub_0000000140C6D100_Link* g_0000000141DEAAD0;   // 0x0000000141DEAAD0

inline unsigned char UNITS_GetVersion(Unit* pUnit) { return !pUnit ? 0 : pUnit->nItemsTxtVersion; }
__forceinline PetType_1400F5CB0* GetPetType_1400F5CB0(unsigned char nVersion, int nType)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nType < 0)
        return nullptr;
    D2DataTablesStrc* pTables = g_aDataTables[nVersion].pDataTables;
    if (static_cast<unsigned long long>(nType) >= pTables->nPetTypes12E0)
        return nullptr;
    return &pTables->pPetTypeTxt[nType];
}

// Calls a function for each pet of the owner that is of the type, or with the flag of the same group of types.
// 0x00000001400F5CB0
void sub_00000001400F5CB0(Unit* pOwner, void (*pfnCallback)(Unit* pOwner, Unit* pPet, void* pContext), void* pContext, int nType, bool bGroup)
{
    const unsigned char nVersion = UNITS_GetVersion(pOwner);
    int nGroup = 0;
    PetType_1400F5CB0* pPetType = GetPetType_1400F5CB0(nVersion, nType);
    if (pPetType)
        nGroup = pPetType->nGroup;
    const int nOwnerId = pOwner->id;
    sub_0000000140C6D100_Link* pNext;
    for (sub_0000000140C6D100_Link* pLink = g_0000000141DEAAD0; pLink; pLink = pNext)
    {
        pNext = pLink->pNext;
        if (pLink->dwOwnerId != nOwnerId)
            continue;
        if (pLink->nType != nType)
        {
            if (!bGroup || !nGroup)
                continue;
            PetType_1400F5CB0* pOther = GetPetType_1400F5CB0(nVersion, pLink->nType);
            if (!pOther || pOther->nGroup != nGroup)
                continue;
        }
        Unit* pPet = CLIENT_FindUnit(pLink->dwUnitId, 1);
        if (pPet)
            pfnCallback(pOwner, pPet, pContext);
    }
}
