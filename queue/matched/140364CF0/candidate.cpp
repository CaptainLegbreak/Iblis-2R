#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc
{
    char p00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x2129];
    D2UnitStrc* pPlayerList[128];          // 0x2230
    D2UnitStrc* pMonsterList[128];         // 0x2630
    D2UnitStrc* pObjectList[128];          // 0x2A30
    D2UnitStrc* pItemList[128];            // 0x2E30
    D2UnitStrc* pMissileList[128];         // 0x3230
};
struct D2PetNodeStrc
{
    int nUnk00;                             // 0x00
    unsigned int nPetId;                    // 0x04
    char p08[0x10];
    D2PetNodeStrc* pNext;                   // 0x18
};
struct D2PetListStrc
{
    D2PetNodeStrc* pFirst;                  // 0x00
    char p08[0x18];
};
struct D2PetsStrc { D2PetListStrc* pLists; };
struct D2DataTablesStrc
{
    char p0000[0x1300];
    int nPetTypes;                          // 0x1300
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* unused;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int id;                        // 0x008
    int mode;                               // 0x00C
    char p10[0x114];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    char p12C[0x2C];
    D2UnitStrc* pListNext;                  // 0x158
};
void sub_00000001403632B0(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nPetId, int nValue);   // 0x00000001403632B0
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);

// The verified bucket lookup, kept here so the compiler sees which registers it leaves alone, as the original's
// whole-program build did.
// 0x0000000140377260
static D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

inline D2UnitStrc* FindUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_0000000140377260(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->id == nUnitId)
            return pUnit;
    return nullptr;
}

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline D2PetListStrc* GetPetList(unsigned char nVersion, D2PetsStrc* pPets, int nType)
{
    if (nType < 0 || nType >= GetTables(nVersion)->nPetTypes) return nullptr; return &pPets->pLists[nType];
}

inline int IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 1;
    if (pUnit->dwFlagEx & 0x10000)
        return 1;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 17;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 12;
    default:
        return (pUnit->secondaryFlags & 0x4000000) != 0;
    }
}

inline int GetPetTypes(D2GameStrc* pGame)
{
    return GetTables(pGame->nItemsTxtVersion)->nPetTypes;
}

// Takes every dead or missing pet, except the hireling, out of a player's pet lists.
// 0x0000000140364CF0
void sub_0000000140364CF0(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2PetsStrc* pPets)
{
    for (int i = 1; i < GetPetTypes(pGame); ++i)
    {
        D2PetListStrc* pList = GetPetList(pGame->nItemsTxtVersion, pPets, i);
        if (!pList || i == 7)
            continue;
        D2PetNodeStrc* pNext;
        for (D2PetNodeStrc* p = pList->pFirst; p; p = pNext)
        {
            pNext = p->pNext;
            const int nPetId = p->nPetId; if (IsDead(FindUnit(pGame, 1, nPetId))) sub_00000001403632B0(pGame, pPlayer, nPetId, 0);
        }
    }
}
