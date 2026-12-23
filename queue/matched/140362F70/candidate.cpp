// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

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
    D2PlayerPetNodeStrc* pPets;             // 0x00
    int nCount;                             // 0x08
    int nMax;                               // 0x0C
    void* pGroup;                           // 0x10
    void* pNext;                            // 0x18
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

struct D2DataTablesStrc
{
    char unk0x00[0x1300];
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

void sub_0000000140362700(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2PlayerPetEntryStrc* pEntry, int bFlag, int bArg5);   // 0x0000000140362700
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

inline D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 0);
    return pUnit->pPlayerData;
}

inline D2PlayerPetEntryStrc* PLAYERPETS_GetEntry(unsigned char nVersion, D2PlayerPetListStrc* pPetList, int nPetType)
{
    if (nPetType >= 0 && nPetType < DATATBLS_GetDataTables(nVersion)->nPetTypeCount)
        return &pPetList->pEntries[nPetType];
    return nullptr;
}

template <class T>
inline void PLAYERPETS_FreeArray(T* const& pSlot)
{
    sub_00000001407D0100();
    T* pArray = pSlot;
    if (pArray)
        FOG_GetAllocator()->pVtbl->Free(FOG_GetAllocator(), reinterpret_cast<char*>(pArray) - 8);
}

inline void PLAYERPETS_Free(void* pBlock)
{
    sub_00000001407D0100();
    FOG_GetAllocator()->pVtbl->Free(FOG_GetAllocator(), pBlock);
}

// Frees the player's pet list: the pets of every type, then the list's two arrays and the list itself.
// 0x0000000140362F70
void PLAYERPETS_FreeList(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pPlayer);
    D2_ASSERT(pPlayerData);
    D2PlayerPetListStrc* pPetList = pPlayerData->pPetList;
    if (!pPetList)
        return;
    for (int nPetType = 1; nPetType < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nPetTypeCount; ++nPetType)
        sub_0000000140362700(pGame, pPlayer, PLAYERPETS_GetEntry(pGame->nItemsTxtVersion, pPetList, nPetType), nPetType == 7, 0);
    PLAYERPETS_FreeArray(pPetList->pGroups);
    PLAYERPETS_FreeArray(pPetList->pEntries);
    PLAYERPETS_Free(pPetList);
    pPlayerData->pPetList = nullptr;
}
