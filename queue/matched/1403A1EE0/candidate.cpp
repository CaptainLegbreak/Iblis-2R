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
struct D2PlayerDataStrc
{
    char p00[0x98];
    D2PetsStrc* pPetList;                   // 0x98
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int id;                        // 0x008
    char p0C[0x4];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char p18[0x140];
    D2UnitStrc* pListNext;                  // 0x158
};
void* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
int sub_0000000140311D80(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pInventory, unsigned char* pBuffer, int nSize, int nArg6, int nArg7);   // 0x0000000140311D80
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

inline D2PetListStrc* GetPlayerPets(unsigned char nVersion, D2PlayerDataStrc* pData, int nType)
{
    if (nType < 0 || nType >= GetTables(nVersion)->nPetTypes) return nullptr;
    if (!pData->pPetList) return nullptr;
    return &pData->pPetList->pLists[nType];
}

inline D2UnitStrc* GetHireling(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2_ASSERT(pPlayer);
    D2_ASSERT(pPlayer->dwUnitType == 0);
    D2PlayerDataStrc* pData = pPlayer->pPlayerData;
    if (!pData)
        return nullptr;
    if (7 >= GetTables(pGame->nItemsTxtVersion)->nPetTypes) return nullptr; if (!pData->pPetList) return nullptr; D2PetListStrc* pList = &pData->pPetList->pLists[7];
    if (!pList || !pList->pFirst)
        return nullptr;
    return FindUnit(pGame, 1, pList->pFirst->nPetId);
}

inline int Write(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char* p, int nSize, int nArg6)
{
    void* pInventory = sub_000000014027D6D0(pUnit);
    return sub_0000000140311D80(pGame, pUnit, pInventory, p, nSize, 0, nArg6);
}

// 0x00000001403A1EE0
int sub_00000001403A1EE0(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned char** ppBuffer, unsigned char* pEnd, int nArg5, int nArg6, int nReserved)
{
    unsigned char* p = *ppBuffer;
    if (pGame->nItemsTxtVersion == 1)
        return 0;
    *reinterpret_cast<unsigned short*>(p) = 0x666A;
    p += 2;
    if (D2UnitStrc* pHireling = GetHireling(pGame, pPlayer))
    {
        void* pInventory; int nSize = (int)(pEnd - p); if (nSize >= nReserved) { pInventory = sub_000000014027D6D0(pHireling); nSize -= nReserved; const int nUsed = sub_0000000140311D80(pGame, pHireling, pInventory, p, nSize, 0, nArg6); if (nUsed < 0) return 5; p += nUsed; }
    }
    *ppBuffer = p;
    return 0;
}
