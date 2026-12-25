// iblis: std:c++17
#include "D2Assert.h"
#include <new>
#include <string.h>

typedef unsigned long long uint64;

// A group of pet types that share one limit, with the list of the pet types in it.
struct PetTypeEntry;
struct PetPool
{
    int nGroup;                             // 0x00
    int nMax;                               // 0x04
    int nCount;                             // 0x08
    PetTypeEntry* pFirst;                   // 0x10

    PetPool();   // 0x000000014031A600
    // The same constructor where it is inlined.
    explicit PetPool(int nZero) : nGroup(0), nMax(0), nCount(0), pFirst(nullptr) {}
};
// One item of the array: value-initialised as a whole, it's cleared before its constructor runs.
struct PetPoolItem
{
    PetPool tPool;                          // 0x00
};
struct PetTypeEntry
{
    char unk0x00[0x10];
    PetPool* pPool;                         // 0x10
    PetTypeEntry* pNextInPool;              // 0x18
};
struct PetTypeList
{
    PetTypeEntry* pEntries;                 // 0x00
    PetPool* pPools;                        // 0x08
};

struct PetTypeRecord
{
    char unk0x00[8];
    int nGroup;                             // 0x08
    char unk0x0C[0xC8 - 0xC];
};
struct D2DataTablesStrc
{
    char unk0x0000[0x12D8];
    PetTypeRecord* pPetTypeTxt;               // 0x12D8
    uint64 nPetTypes;                       // 0x12E0
    char unk0x12E8[0x10];
    unsigned int nPetGroups;                // 0x12F8
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(uint64 nSize, uint64 nAlignment);
};
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline unsigned int DATATBLS_GetPetGroupCount(unsigned char nVersion)
{
    return DATATBLS_GetDataTables(nVersion)->nPetGroups;
}

inline int DATATBLS_GetPetTypeCount(unsigned char nVersion)
{
    return static_cast<int>(DATATBLS_GetDataTables(nVersion)->nPetTypes);
}

inline PetTypeRecord* DATATBLS_GetPetType(unsigned char nVersion, int nPetType)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    if (nPetType < 0 || static_cast<uint64>(nPetType) >= pDataTables->nPetTypes)
        return nullptr;
    return &pDataTables->pPetTypeTxt[nPetType];
}

template <class T>
inline T* NewArray(IAllocator_415AEB00* pAllocator, uint64 nCount)
{
    void* pMemory = pAllocator->Alloc(nCount * sizeof(T) + 8, 8);
    if (!pMemory)
        return nullptr;
    *static_cast<uint64*>(pMemory) = nCount;
    char* pItems = static_cast<char*>(pMemory) + 8;
    for (uint64 i = 0; i < nCount; ++i)
        new (pItems + i * sizeof(T)) T(0);
    return reinterpret_cast<T*>(pItems);
}

inline IAllocator_415AEB00* GetPool()
{
    sub_000000014075F1C0();
    return &allocator;
}

inline PetPool* FindPool(PetPool* pFirst, PetPool* pLast, int nGroup)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (pFirst->nGroup == nGroup || !pFirst->nGroup)
            break;
    }
    return pFirst;
}

inline PetTypeEntry* GetEntry(unsigned char nVersion, PetTypeList* pList, int nPetType)
{
    if (nPetType >= 0 && nPetType < DATATBLS_GetPetTypeCount(nVersion))
        return &pList->pEntries[nPetType];
    return nullptr;
}

// Makes a player's pet groups and links each pet type to the group it counts in.
// 0x0000000140316DC0
void sub_0000000140316DC0(unsigned char nVersion, PetTypeList* pList)
{
    const unsigned int nPools = DATATBLS_GetPetGroupCount(nVersion);
    if (!nPools)
        return;
    IAllocator_415AEB00* const pAllocator = GetPool();
    pList->pPools = &(new (NewArray<PetPool>(pAllocator, nPools)) PetPoolItem[nPools]())->tPool;
    for (unsigned int i = 0; i < nPools; ++i)
        pList->pPools[i].nGroup = 0;
    for (int nPetType = 0; nPetType < DATATBLS_GetPetTypeCount(nVersion); ++nPetType)
    {
        PetTypeRecord* pRecord = DATATBLS_GetPetType(nVersion, nPetType);
        if (!pRecord)
            continue;
        const int nGroup = pRecord->nGroup;
        if (!nGroup)
            continue;
        PetPool* pPool = FindPool(pList->pPools, pList->pPools + nPools, nGroup);
        pPool->nGroup = nGroup;
        PetTypeEntry* pEntry = GetEntry(nVersion, pList, nPetType);
        pEntry->pPool = pPool;
        PetTypeEntry** ppLast = &pPool->pFirst;
        while (*ppLast)
            ppLast = &(*ppLast)->pNextInPool;
        *ppLast = pEntry;
    }
}
