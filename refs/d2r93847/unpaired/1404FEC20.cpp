// iblis: std:c++17
// 0x00000001404FEC20  Source/D2Game/Player/PlayerPets.cpp
// D2R-only (player pets). Sets up a player's pet groups: allocates the group array (array new through the pet
// allocator, the count before the array as 0x1404FEEC0 frees it), then for each pet type with a group (PetType.txt
// +0x08) finds or claims the group's slot (assert line 178) and links the type's entry into it (line 184).
// The PetType record is the verified 0x14013A4F0 accessor (CmnAccess.h line 1623), defined here so it inlines.
#include "D2Assert.h"

typedef unsigned long long size_t;

struct D2PlayerPetGroupStrc;

struct D2PlayerPetEntryStrc
{
    char _unk0x00[0x10];
    D2PlayerPetGroupStrc* pGroup;                    // +0x10
    D2PlayerPetEntryStrc* pNext;                     // +0x18
};

struct D2PlayerPetListStrc
{
    char _unk0x00[0x8];
    unsigned char* pNodeBlock;                       // +0x08
};

struct D2AllocatorStrc
{
    virtual void V00();
    virtual void* Alloc(size_t nSize, size_t nAlign);   // +0x08
    virtual void V10();
    virtual void V18();
    virtual void Free(void* pBlock);                    // +0x20
};

void sub_0000000140A20BB0();   // 0x0000000140A20BB0
D2AllocatorStrc* sub_0000000140A20C80();   // 0x0000000140A20C80

struct D2PlayerPetGroupStrc
{
    int nId = 0;                                     // +0x00
    int nMax = 0;                                    // +0x04
    int nCount = 0;                                  // +0x08
    D2PlayerPetEntryStrc* pFirst = nullptr;          // +0x10

    ~D2PlayerPetGroupStrc()
    {
    }

};

inline void* operator new[](size_t, void* pWhere) noexcept
{
    return pWhere;
}

inline void* operator new(size_t, void* pWhere) noexcept
{
    return pWhere;
}

// the pet allocator's array new: the count before the array (0x1404FEEC0 frees from array - 8)
template <typename T>
inline T* PLAYERPETS_NewArray(size_t nCount)
{
    size_t* pBlock = static_cast<size_t*>(sub_0000000140A20C80()->Alloc(nCount * sizeof(T) + sizeof(size_t), 8));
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

struct D2PetTypeTxt
{
    unsigned char pad0000[0x8];
    int nField08;                                    // +0x08
    unsigned char pad000C[0xBC];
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
    BlzVector<D2PetTypeTxt> tPetTypes;               // +0x12D8
};

D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90
// iblis: differs the callers pass the data set as a byte (movzx ecx), as the verified 0x1400975B0 declares it
unsigned int sub_0000000140300D20(unsigned char nDataSet);   // 0x0000000140300D20
D2PlayerPetEntryStrc* sub_00000001405013F0_GetEntry(unsigned char nDataSet, D2PlayerPetListStrc* pPetList, int nPetType);   // 0x00000001405013F0

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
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

// 0x00000001404FEC20
void sub_00000001404FEC20(unsigned char nDataSet, D2PlayerPetListStrc* pPetList)
{
    const unsigned int nGroups = sub_0000000140300D20(nDataSet);
    if (!nGroups)
    {
        return;
    }

#line 147 "D2Game\\src\\Player\\PlayerPets.cpp"
    D2_ASSERT(!pPetList->pNodeBlock);
    sub_0000000140A20BB0();
    pPetList->pNodeBlock = reinterpret_cast<unsigned char*>(new (PLAYERPETS_NewArray<D2PlayerPetGroupStrc>(nGroups)) D2PlayerPetGroupStrc[nGroups]());
    D2PlayerPetGroupStrc* pGroups = reinterpret_cast<D2PlayerPetGroupStrc*>(pPetList->pNodeBlock);
    for (unsigned int i = 0; i < nGroups; ++i)
    {
        reinterpret_cast<D2PlayerPetGroupStrc*>(pPetList->pNodeBlock)[i].nId = 0;
    }

    for (int nPetType = 0; nPetType < NarrowCast<int>(DATATBLS_GetDataTables(nDataSet)->tPetTypes.nSize); ++nPetType)
    {
        D2PetTypeTxt* pPetTypeTxt = sub_000000014013A4F0_GetPetTypeRecord(nDataSet, nPetType);
        if (!pPetTypeTxt || !pPetTypeTxt->nField08)
        {
            continue;
        }

        const int nGroup = pPetTypeTxt->nField08;
        D2PlayerPetGroupStrc* pGroup = reinterpret_cast<D2PlayerPetGroupStrc*>(pPetList->pNodeBlock);
        D2PlayerPetGroupStrc* pEnd = pGroup + nGroups;
        for (; pGroup != pEnd; ++pGroup)
        {
            if (pGroup->nId == nGroup || !pGroup->nId)
            {
                break;
            }
        }

#line 178 "D2Game\\src\\Player\\PlayerPets.cpp"
        D2_ASSERT(pGroup && pGroup != pEnd);
        pGroup->nId = nGroup;
        D2PlayerPetEntryStrc* pEntry = sub_00000001405013F0_GetEntry(nDataSet, pPetList, nPetType);
#line 184 "D2Game\\src\\Player\\PlayerPets.cpp"
        D2_ASSERT(!pEntry->pGroup);
        pEntry->pGroup = pGroup;
        D2PlayerPetEntryStrc** ppLink = &pGroup->pFirst;
        while (*ppLink)
        {
            ppLink = &(*ppLink)->pNext;
        }
        *ppLink = pEntry;
    }
}
