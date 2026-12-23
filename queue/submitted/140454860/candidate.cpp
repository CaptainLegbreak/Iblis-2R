#include "D2Assert.h"

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2UnitStrc;
struct D2PlayerPetStrc
{
    char unk0x00[0x4];
    int nUnitGUID;                          // 0x04
    char unk0x08[0x10];
    D2PlayerPetStrc* pNext;                 // 0x18
};
struct D2PlayerPetHeadStrc;
struct Record_140362190
{
    D2PlayerPetStrc* pFirstPet;             // 0x00
    char unk0x08[0x8];
    D2PlayerPetHeadStrc* pHead;             // 0x10
    Record_140362190* pNext;                // 0x18
};
struct D2PlayerPetHeadStrc
{
    char unk0x00[0x10];
    Record_140362190* pFirst;               // 0x10
};
struct D2PlayerDataStrc
{
    char unk0x00[0x98];
    Record_140362190** pPetList;              // 0x98
};
struct D2DynamicPathStrc
{
    char unk0x00[0x70];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0x4];
    int dwUnitId;                           // 0x008
    char unk0x0C[0x4];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char unk0x18[0x20];
    D2DynamicPathStrc* pDynamicPath;        // 0x038
    char unk0x40[0x17D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2SkillsTxt
{
    char unk0x000[0x112];
    signed char nPetType;                   // 0x112
};
struct D2DataTablesStrc
{
    char unk0x0000[0x1300];
    int nPetTypeCount;                      // 0x1300
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760
Record_140362190* sub_0000000140362190(unsigned char nVersion, Record_140362190** ppRecords, int nIndex);   // 0x0000000140362190
int sub_0000000140363C70(D2UnitStrc* pPlayer, int nUnitGUID);   // 0x0000000140363C70

inline D2UnitStrc* SUNIT_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_0000000140378760(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    D2UnitStrc* pTarget = pPath ? pPath->pTargetUnit : nullptr;
    return pTarget != pUnit ? pTarget : nullptr;
}

__forceinline bool DATATBLS_IsPetType(D2GameStrc* pGame, int nPetType)
{
    return nPetType > 0 && nPetType < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nPetTypeCount;
}

__forceinline bool DATATBLS_IsPetType(D2GameStrc* pGame, signed char nPetType)
{
    return nPetType > 0 && nPetType < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nPetTypeCount;
}

inline Record_140362190* PLAYERPETS_GetPets(D2UnitStrc* pPlayer, int nPetType)
{
    D2_ASSERT(pPlayer->dwUnitType == 0);
    if (!pPlayer->pPlayerData)
        return nullptr;
    if (!pPlayer->pPlayerData->pPetList)
        return nullptr;
    return sub_0000000140362190(pPlayer->nItemsTxtVersion, pPlayer->pPlayerData->pPetList, nPetType);
}

inline D2PlayerPetStrc* PLAYERPETS_FindPet(Record_140362190* pPets, int nUnitGUID)
{
    for (D2PlayerPetStrc* pPet = pPets->pFirstPet; pPet; pPet = pPet->pNext)
    {
        if (pPet->nUnitGUID == nUnitGUID)
            return pPet;
    }
    return nullptr;
}

inline int PLAYERPETS_HasPet(D2UnitStrc* pPlayer, int nUnitGUID, int nPetType)
{
    Record_140362190* pPets = PLAYERPETS_GetPets(pPlayer, nPetType);
    if (!pPets)
        return 0;
    if (PLAYERPETS_FindPet(pPets, nUnitGUID))
        return 1;
    if (!pPets->pHead)
        return 0;
    for (Record_140362190* pOther = pPets->pHead->pFirst; pOther; pOther = pOther->pNext)
    {
        if (pOther != pPets && PLAYERPETS_FindPet(pOther, nUnitGUID))
            return 1;
    }
    return 0;
}

// Whether the unit that a player points at is a pet of theirs, of the skill's pet type when it names one.
// 0x0000000140454860
int sub_0000000140454860(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillsTxt* pSkillsTxt = reinterpret_cast<D2SkillsTxt*>(sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId));
    if (!pSkillsTxt)
        return 0;
    D2UnitStrc* pTarget = SUNIT_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
        return 0;
    if (DATATBLS_IsPetType(pGame, pSkillsTxt->nPetType))
    {
        if (PLAYERPETS_HasPet(pUnit, pTarget->dwUnitId, pSkillsTxt->nPetType))
            return 1;
        return 0;
    }
    const int nPetType = sub_0000000140363C70(pUnit, pTarget->dwUnitId);
    if (DATATBLS_IsPetType(pGame, nPetType))
        return 1;
    return 0;
}
