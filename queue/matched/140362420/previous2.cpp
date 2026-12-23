// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

#include <cstring>
#include <new>

struct D2UnitStrc;
struct D2PlayerPetNodeStrc
{
    unsigned int nFlags;                    // 0x00
    int nPetId;                             // 0x04
    int nValue00;                           // 0x08
    int nValue04;                           // 0x0C
    int nValue08;                           // 0x10
    int unk0x14;
    D2PlayerPetNodeStrc* pNext;             // 0x18
};
struct D2PlayerPetEntryStrc
{
    __declspec(noinline) D2PlayerPetEntryStrc() = default;   // 0x0000000140365A80

    D2PlayerPetNodeStrc* pPets;             // 0x00
    int nCount;                             // 0x08
    int nMax;                               // 0x0C
    void* pGroup = nullptr;                 // 0x10
    void* pNext = nullptr;                  // 0x18
};
struct D2PlayerPetListStrc
{
    D2PlayerPetEntryStrc* pEntries;         // 0x00
    void* pGroups;                          // 0x08
};
struct D2PlayerDataStrc
{
    char unk0x00[0x98];
    D2PlayerPetListStrc* pPetList;          // 0x98
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char unk0x0C[0x4];
    D2PlayerDataStrc* pPlayerData;          // 0x010
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct D2PetTypeTxt
{
    char unk0x00[0xE];
    short nBaseMax;                         // 0x0E
    char unk0x10[0xB8];
};
struct D2DataTablesStrc
{
    char unk0x00[0x12F8];
    D2PetTypeTxt* pPetTypeTxt;              // 0x12F8
    unsigned long long nRecords_12F8;       // 0x1300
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

struct IAllocator_415AEB00;
struct AllocatorVtbl
{
    void (*pReserved)();                    // 0x00
    void* (*Alloc)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);   // 0x08
    void (*pReserved10[2])();               // 0x10
    void (*Free)(IAllocator_415AEB00* pAllocator, void* pBlock);   // 0x20
};
struct IAllocator_415AEB00
{
    AllocatorVtbl* pVtbl;                   // 0x00
};
extern char allocator[];   // 0x0000000141D0B100
// iblis: differs the same object under the type this unit uses
void sub_00000001407D0100();   // 0x00000001407D0100
// iblis: differs the same object under the type this unit uses

inline IAllocator_415AEB00* FOG_GetAllocator()
{
    return ((IAllocator_415AEB00*)allocator);
}

void sub_0000000140362F70(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x0000000140362F70
void sub_00000001403621F0(unsigned char nVersion, D2PlayerPetListStrc* pPetList);   // 0x00000001403621F0
void sub_0000000140363180(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nPetType, int nBaseMax, bool bUpdate);   // 0x0000000140363180

inline D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 0);
    return pUnit->pPlayerData;
}

inline int DATATBLS_GetPetTypeCount(unsigned char nVersion)
{
    return static_cast<int>(DATATBLS_GetDataTables(nVersion)->nRecords_12F8);
}

inline const D2PetTypeTxt* DATATBLS_GetPetTypeTxtRecord(unsigned char nVersion, int nPetType)
{
    const D2DataTablesStrc* pTables = DATATBLS_GetDataTables(nVersion);
    if (nPetType >= 0 && static_cast<unsigned long long>(nPetType) < pTables->nRecords_12F8)
        return &pTables->pPetTypeTxt[nPetType];
    return nullptr;
}

inline D2PlayerPetEntryStrc* PLAYERPETS_NewEntries(unsigned long long nCount)
{
    unsigned long long* pBlock = static_cast<unsigned long long*>(FOG_GetAllocator()->pVtbl->Alloc(FOG_GetAllocator(), nCount * sizeof(D2PlayerPetEntryStrc) + 8, 8));
    if (!pBlock)
        return nullptr;
    *pBlock = nCount;
    D2PlayerPetEntryStrc* pEntries = reinterpret_cast<D2PlayerPetEntryStrc*>(pBlock + 1);
    for (unsigned long long i = 0; i < nCount; ++i)
    {
        pEntries[i].pGroup = nullptr;
        pEntries[i].pNext = nullptr;
    }
    return pEntries;
}

// Gives a player an empty pet list: one entry for every pet type, each with its type's maximum.
// 0x0000000140362420
void PLAYERPETS_CreateList(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pPlayer);
    D2_ASSERT(pPlayerData);
    if (pPlayerData->pPetList)
        sub_0000000140362F70(pGame, pPlayer);
    sub_00000001407D0100();
    D2PlayerPetListStrc* pPetList = static_cast<D2PlayerPetListStrc*>(FOG_GetAllocator()->pVtbl->Alloc(FOG_GetAllocator(), sizeof(D2PlayerPetListStrc), 16));
    *pPetList = {};
    pPlayerData->pPetList = pPetList;
    sub_00000001407D0100();
    const unsigned long long nCount = DATATBLS_GetPetTypeCount(pGame->nItemsTxtVersion);
    pPetList->pEntries = new (PLAYERPETS_NewEntries(nCount)) D2PlayerPetEntryStrc[nCount]();
    sub_00000001403621F0(pGame->nItemsTxtVersion, pPetList);
    for (int nPetType = 0; nPetType < DATATBLS_GetPetTypeCount(pGame->nItemsTxtVersion); ++nPetType)
    {
        const D2PetTypeTxt* pPetTypeTxtRecord = DATATBLS_GetPetTypeTxtRecord(pGame->nItemsTxtVersion, nPetType);
        if (pPetTypeTxtRecord)
            sub_0000000140363180(pGame, pPlayer, nPetType, pPetTypeTxtRecord->nBaseMax, true);
    }
}
