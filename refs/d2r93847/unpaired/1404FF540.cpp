// 0x00000001404FF540  Source/D2Game/Player/PlayerPets.cpp
// D2R-only (player pets). Builds a player's pet list: frees the old one (the verified 0x1404FEEC0, defined here so
// it inlines), allocates the list and its per-type entry array from the pet pool (array new with the count before
// the array, the shape of 0x1404FEC20), sets up the groups (0x1404FEC20), then sets every pet type's maximum to
// PetType.txt's base (+0x0E) through 0x140501830. The PetType record is the verified 0x14013A4F0 accessor.
#include "D2Assert.h"

typedef unsigned long long size_t;

struct D2UnitStrc;

struct D2GameStrc
{
    unsigned char pad0000[0x106];
    unsigned char nDataSet;                            // +0x106
};

struct D2PetTypeTxt
{
    unsigned char pad0000[0xE];
    short nBaseMax;                                    // +0x0E
    unsigned char pad0010[0xB8];
};

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const unsigned long long* pIndex, const unsigned long long* pSize); // 0x0000000140075BF0

template<class Row> struct BlzVector
{
    Row* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    unsigned long long nReserved;

    __forceinline unsigned long long size() const { return nSize; }

    __forceinline Row& operator[](unsigned long long n)
    {
        if (n >= nSize)
        {
            if ([&n, this](...) -> bool
            {
#line 459 "package_cache\\blz\\3.11.4\\include\\blz\\vector.h"
                static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n < m_size" };
                return D2_ReportSizeComparison(&site, &n, &nSize);
            }())
                __debugbreak();
        }
        return pData[n];
    }
};

struct D2DataTablesStrc
{
    unsigned char pad0000[0x12D8];
    union
    {
        BlzVector<D2PetTypeTxt> tPetTypes;             // +0x12D8
        struct
        {
            D2PetTypeTxt* pPetTypeTxt;                 // +0x12D8
            unsigned long long nPetTypeTxtRecordCount; // +0x12E0
        };
    };
};

struct D2PlayerPetNodeStrc;

struct D2PlayerPetEntryStrc
{
    D2PlayerPetNodeStrc* pPets;                        // +0x00
    int nValue;                                        // +0x08
    int nMax;                                          // +0x0C
    D2PlayerPetEntryStrc* pLinked = nullptr;           // +0x10
    D2PlayerPetEntryStrc* pNext = nullptr;             // +0x18
};

struct D2PlayerPetListStrc
{
    unsigned char* pEntryBlock;                        // +0x00
    unsigned char* pNodeBlock;                         // +0x08
};

struct D2PlayerDataStrc
{
    unsigned char pad0000[0x98];
    D2PlayerPetListStrc* pPetList;                     // +0x98
};

struct D2AllocatorStrc;

struct D2AllocatorVTableStrc
{
    void (*pReserved0)();
    void* (*pfAlloc)(D2AllocatorStrc* pPool, size_t nSize, size_t nAlign);   // +0x08
    void (*pReserved10[2])();
    void (*pfFree)(D2AllocatorStrc* pPool, void* pBlock);   // +0x20
};

struct D2AllocatorStrc
{
    const D2AllocatorVTableStrc* pVTable;
};

D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet);   // 0x0000000140300A90
// iblis: differs the callers pass the data set as a byte (movzx ecx), as the verified 0x1400975B0 declares it
D2PlayerPetEntryStrc* sub_00000001405013F0_GetEntry(unsigned char nDataSet, D2PlayerPetListStrc* pPetList, int nPetType);   // 0x00000001405013F0
void sub_0000000140501120(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2PlayerPetEntryStrc* pEntry, int bFlag1, int bFlag2);   // 0x0000000140501120
void sub_00000001404FEC20(unsigned char nDataSet, D2PlayerPetListStrc* pPetList);   // 0x00000001404FEC20
void sub_0000000140501830_SetPetTypeMax(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nPetType, int nMax, bool bUpdate);   // 0x0000000140501830
void sub_0000000140A20BB0();   // 0x0000000140A20BB0
D2AllocatorStrc* sub_0000000140A20C80();   // 0x0000000140A20C80

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

inline void* operator new[](size_t, void* pWhere) noexcept
{
    return pWhere;
}

inline void* operator new(size_t, void* pWhere) noexcept
{
    return pWhere;
}

// the pet pool's array new: the count before the array (0x1404FEEC0 frees from array - 8)
template <typename T>
inline T* PLAYERPETS_NewArray(size_t nCount)
{
    D2AllocatorStrc* pPool = sub_0000000140A20C80();
    void* (*pfAlloc)(D2AllocatorStrc*, size_t, size_t) = pPool->pVTable->pfAlloc;
    size_t* pBlock = static_cast<size_t*>(pfAlloc(pPool, nCount * sizeof(T) + sizeof(size_t), 8));
    if (!pBlock)
    {
        return nullptr;
    }

    *pBlock = nCount;
    T* pArray = reinterpret_cast<T*>(pBlock + 1);
    for (size_t i = 0; i < nCount; ++i)
    {
        new (&pArray[i]) T;
    }
    return pArray;
}

inline void PLAYERPETS_FreeArray(unsigned char* const& rArray)
{
    sub_0000000140A20BB0();
    unsigned char* pArray = rArray;
    if (pArray)
    {
        D2AllocatorStrc* pPool = sub_0000000140A20C80();
        pPool->pVTable->pfFree(pPool, pArray - 8);
    }
}

// 0x000000014013A4F0
D2PetTypeTxt* sub_000000014013A4F0_GetPetTypeRecord(unsigned char nDataSet, int nPetType)
{
    D2DataTablesStrc* pTables = DATATBLS_GetDataTables(nDataSet);
#line 1623 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(nPetType >= 0 && static_cast<unsigned long long>(nPetType) < pTables->tPetTypes.size());
    if (nPetType < 0 || static_cast<unsigned long long>(nPetType) >= pTables->tPetTypes.size())
        return nullptr;
    return &pTables->tPetTypes[nPetType];
}

// 0x00000001404FEEC0
void sub_00000001404FEEC0_FreePets(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pPlayer);
#line 496 "D2Game\\src\\Player\\PlayerPets.cpp"
    D2_ASSERT(pPlayerData);

    D2PlayerPetListStrc* pPetList = pPlayerData->pPetList;
    if (!pPetList)
    {
        return;
    }

    for (int nPetType = 1; nPetType < NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nPetTypeTxtRecordCount); ++nPetType)
    {
        sub_0000000140501120(pGame, pPlayer, sub_00000001405013F0_GetEntry(pGame->nDataSet, pPetList, nPetType), nPetType == 7, 0);
    }

    PLAYERPETS_FreeArray(pPetList->pNodeBlock);
    PLAYERPETS_FreeArray(pPetList->pEntryBlock);
    sub_0000000140A20BB0();
    D2AllocatorStrc* pPool = sub_0000000140A20C80();
    pPool->pVTable->pfFree(pPool, pPetList);
    pPlayerData->pPetList = nullptr;
}

// 0x00000001404FF540
void sub_00000001404FF540_InitPets(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pPlayer);
#line 222 "D2Game\\src\\Player\\PlayerPets.cpp"
    D2_ASSERT(pPlayerData);
    if (pPlayerData->pPetList)
    {
        sub_00000001404FEEC0_FreePets(pGame, pPlayer);
    }

    sub_0000000140A20BB0();
    D2AllocatorStrc* pPool = sub_0000000140A20C80();
    void* (*pfAlloc)(D2AllocatorStrc*, size_t, size_t) = pPool->pVTable->pfAlloc;
    D2PlayerPetListStrc* pPetList = new (pfAlloc(pPool, sizeof(D2PlayerPetListStrc), 0x10)) D2PlayerPetListStrc();
    pPlayerData->pPetList = pPetList;

    sub_0000000140A20BB0();
    const int nCount = NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nPetTypeTxtRecordCount);
    pPetList->pEntryBlock = reinterpret_cast<unsigned char*>(new (PLAYERPETS_NewArray<D2PlayerPetEntryStrc>(nCount)) D2PlayerPetEntryStrc[nCount]());
    sub_00000001404FEC20(pGame->nDataSet, pPetList);

    for (int nPetType = 0; nPetType < NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nPetTypeTxtRecordCount); ++nPetType)
    {
        D2PetTypeTxt* pPetTypeTxt = sub_000000014013A4F0_GetPetTypeRecord(pGame->nDataSet, nPetType);
        if (pPetTypeTxt)
        {
            sub_0000000140501830_SetPetTypeMax(pGame, pPlayer, nPetType, pPetTypeTxt->nBaseMax, true);
        }
    }
}
