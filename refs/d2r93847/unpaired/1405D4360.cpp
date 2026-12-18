// iblis: std:c++17
// 0x00000001405D4360  D2Game\src\Ai\AiPet.cpp
// D2R-only (pet AI). Collects the targets of a pet's state-giving skills: for each pet record in mode 1 (and not
// skipped), clears its target and, when its skill (+0x14) has a state (+0xA0) with a StatesTxt row, appends a target
// slot to a local list with 10 inline slots (0x1405D1F10): the slot takes players / the owner's pets by the skill's
// flags (+0x27 against the bit masks 4 and 2), and either keeps the state's group (StatesTxt +0x1E) or pushes the
// state (0x1405D2E00). When some slot has a group, every state of that group is pushed into the matching slots
// (push_back inlined). Then every slot whose states the unit is in none of gets the unit as target; when some slot is
// still open and takes players, the owner's units are searched through 0x140506F90 with the visitor 0x1405D58A0.
// The skill record is the verified SKILLS_GetSkillsTxtRecord (0x140097790) and the int vector the verified
// 0x1405D2E00's, both defined here so they inline as in the original (the first push_back stays a call).

typedef unsigned long long size_t;
typedef unsigned long long Size;

#include "D2Assert.h"

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2UnitStrc;

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite);   // 0x0000000140075FF0
bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const size_t* pValue, const size_t* pMax);   // 0x0000000140075BF0

struct D2SkillsTxt
{
    unsigned char pad0x000[0x27];
    unsigned char nFlags27;                      // +0x27
    unsigned char pad0x028[0xA0 - 0x28];
    short wAuraState;                                // +0xA0
    unsigned char pad0x0A2[0x2EC - 0xA2];
};

struct D2StatesTxt
{
    char _unk0x00[0x1E];
    unsigned short wGroup;                           // +0x1E
    char _unk0x20[0x24];
};

template <class Row> struct TxtVector
{
    Row* pData;
    Size nSize;

    __forceinline const Row& operator[](Size n) const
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

    Size size() const { return nSize; }
};

struct D2DataTables
{
    unsigned char pad0x000[0x290];
    TxtVector<D2StatesTxt> tStates;                  // +0x290
    unsigned char pad0x2A0[0x11B0 - 0x2A0];
    TxtVector<D2SkillsTxt> skills;                   // +0x11B0
};

D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
const D2StatesTxt* sub_000000014021B0C0(unsigned char nDataSet, int nState);   // 0x000000014021B0C0
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
extern const unsigned int gInTownMask;   // 0x0000000141D996D8
extern const unsigned char g_0000000141D996D4;   // 0x0000000141D996D4

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pReserved0)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, size_t nSize, size_t nAlign);   // +0x08
    void (*pReserved10[2])();
    void (*pfFree)(DamageAllocator* pAllocator, void* pBlock);                    // +0x20
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

template <typename T>
inline const T& BlzMax(const T& a, const T& b)
{
    return b >= a ? b : a;
}

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

struct AiPetIntVector
{
    int* pData;                                      // +0x00
    size_t nSize;                                    // +0x08
    size_t nCapacity : 63;                           // +0x10
    size_t bInline : 1;
    int aInline[10];                                 // +0x18

    size_t MaxSize()
    {
        return 0x1FFFFFFFFFFFFFFF;
    }

    __forceinline void Reserve(size_t n);
    void PushBack(const int& nValue);


    __forceinline ~AiPetIntVector()
    {
        if (!bInline)
        {
            void* const pAllocation = pData;
            DamageAllocator* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
            pData = nullptr;
        }
    }
};

bool D2_ReportSizeComparison(D2AssertSite* pSite, const size_t& nValue, const size_t& nMax);   // 0x0000000140075BF0
// iblis: differs the vector.h:421 record of this file's lambda (0x14051DB20) is D2Assert.h's four-field D2AssertSite and the values go by reference, as in the verified 0x1405D2E00

__forceinline void AiPetIntVector::Reserve(size_t n)
{
    if (n > MaxSize())
    {
        if ([&n, this](...) -> bool
            {
#line 421 "package_cache\\blz\\3.11.4\\include\\blz\\vector.h"
                static D2AssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed" };
                const size_t nMax = MaxSize();
                return D2_ReportSizeComparison(&site, n, nMax);
            }())
            __debugbreak();
    }

    size_t nNewCapacity = n;
    if (nNewCapacity <= this->nCapacity)
    {
        return;
    }

    const size_t nGrown = this->nCapacity + this->nCapacity / 2;
    nNewCapacity = BlzMax(nNewCapacity, nGrown);

    this->nCapacity = nNewCapacity;
    DamageAllocator* pAllocator = FOG_GetAllocator();
    void* (*pfAlloc)(DamageAllocator*, size_t, size_t) = pAllocator->pVTable->pfAlloc;
    int* pData = static_cast<int*>(pfAlloc(pAllocator, nNewCapacity * sizeof(int), 0x10));

    int* pDest = pData;
    int* pEnd = this->pData + this->nSize;
    for (int* pSource = this->pData; pSource != pEnd; ++pSource, ++pDest)
    {
        *pDest = *pSource;
    }

    if (!this->bInline)
    {
        int* pOld = this->pData;
        DamageAllocator* pFreeAllocator = FOG_GetAllocator();
        pFreeAllocator->pVTable->pfFree(pFreeAllocator, pOld);
    }

    this->pData = pData;
    this->bInline = 0;
}

// 0x00000001405D2E00
inline void AiPetIntVector::PushBack(const int& nValue)
{
    const size_t nIndex = &nValue - pData;
    if (nSize == nCapacity)
    {
        Reserve(nCapacity + 1);
    }

    int* pDest = &pData[nSize];
    if (nIndex < nSize)
    {
        *pDest = pData[nIndex];
    }
    else
    {
        *pDest = nValue;
    }
    ++nSize;
}


struct AiPetRecord
{
    D2UnitStrc* pTarget;                             // +0x00
    char _unk0x08[0xC];
    int nSkillId;                                    // +0x14
    char _unk0x18[0xC];
    unsigned char nMode;                             // +0x24
    unsigned char bSkip;                             // +0x25
    char _unk0x26[0x2];
};

struct AiPetRecordVector
{
    AiPetRecord* pData;                              // +0x00
    size_t nSize;                                    // +0x08
};

// a target slot (0x1405D58A0's AiPetTargetSlot)
struct AiPetEntry
{
    D2UnitStrc** ppTarget;                           // +0x00
    AiPetIntVector tValues;                          // +0x08
    int nGroup;                                      // +0x48
    bool bTakesPlayers;                              // +0x4C
    bool bTakesOwnerPets;                            // +0x4D
};

struct alignas(16) AiPetEntryList
{
    AiPetEntry* pData;                               // +0x00
    size_t nSize;                                    // +0x08
    size_t nCapacity : 63;                           // +0x10
    size_t bInline : 1;
    alignas(8) unsigned char aInline[10 * sizeof(AiPetEntry)];   // +0x18

    AiPetEntryList()
    {
        nSize = 0;
        pData = reinterpret_cast<AiPetEntry*>(aInline);
        nCapacity = 10;
        bInline = 1;
    }

    ~AiPetEntryList()
    {
        for (AiPetEntry* pEntry = pData, *pEnd = pData + nSize; pEntry != pEnd; ++pEntry)
        {
            pEntry->tValues.~AiPetIntVector();
        }

        if (!bInline)
        {
            void* const pAllocation = pData;
            DamageAllocator* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }

    AiPetEntry& EmplaceBack(D2UnitStrc* pUnit);   // 0x00000001405D1F10
};

struct AiPetTargetSearch
{
    AiPetEntryList* pSlots;                          // +0x00
    D2UnitStrc* pSelf;                               // +0x08
    D2UnitStrc* pOwner;                              // +0x10
    bool bTakesOwnerPets;                            // +0x18
};

void sub_00000001405D58A0_VisitPetTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, AiPetTargetSearch* pSearch);   // 0x00000001405D58A0
void sub_0000000140506F90(D2GameStrc* pGame, D2UnitStrc* pPlayer, void (*pfCallback)(D2GameStrc*, D2UnitStrc*, void*), void* pContext);   // 0x0000000140506F90

// 0x0000000140097790
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill)
{
    const D2DataTables* dataTable = DATATBLS_GetDataTables(nDataSet);
    if (!(nSkill >= 0 && size_t(nSkill) < dataTable->skills.size()))
    {
        if ([](...) -> bool
        {
#line 1012 "D2Common\\include\\D2Common\\CmnAccess.h"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: nSkill >= 0 && size_t(nSkill) < dataTable->skillDataTbl.size()" };
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
    }

    if (nSkill >= 0 && size_t(nSkill) < dataTable->skills.size())
        return &dataTable->skills[size_t(nSkill)];

    return nullptr;
}

inline const D2StatesTxt* DATATBLS_GetStatesTxtRecord(unsigned char nDataSet, int nState)
{
    const D2DataTables* pTables = DATATBLS_GetDataTables(nDataSet);
#line 1479 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(nState >= 0 && static_cast<Size>(nState) < pTables->tStates.nSize);
    if (nState < 0 || static_cast<Size>(nState) >= pTables->tStates.nSize)
    {
        return nullptr;
    }

    const TxtVector<D2StatesTxt>& tStates = pTables->tStates;
    return &tStates[nState];
}

__forceinline bool AIPET_IsInAnyState(D2UnitStrc* pUnit, const AiPetEntry& tSlot)
{
    const int* const pEnd = tSlot.tValues.pData + tSlot.tValues.nSize;
    for (const int* pState = tSlot.tValues.pData; pState != pEnd; ++pState)
    {
        if (STATES_CheckState(pUnit, *pState))
        {
            return true;
        }
    }
    return false;
}

// 0x00000001405D4360
void sub_00000001405D4360(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pOwner, AiPetRecordVector* pRecords)
{
    AiPetEntryList tSlots;
    bool bTakesPlayers = false;
    bool bTakesOwnerPets = false;
    bool bGroups = false;
    for (AiPetRecord* pRecord = pRecords->pData, *pEnd = pRecords->pData + pRecords->nSize; pRecord != pEnd; ++pRecord)
    {
        if (pRecord->nMode != 1 || pRecord->bSkip)
        {
            continue;
        }

        const int nSkillId = pRecord->nSkillId;
        pRecord->pTarget = nullptr;
        const D2SkillsTxt* pSkillsTxt = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
        if (!pSkillsTxt || pSkillsTxt->wAuraState < 0
            || pSkillsTxt->wAuraState >= NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->tStates.nSize))
        {
            continue;
        }

        const D2StatesTxt* pStatesTxt = sub_000000014021B0C0(pGame->nDataSet, pSkillsTxt->wAuraState);
        if (!pStatesTxt)
        {
            continue;
        }

        AiPetEntry& tSlot = tSlots.EmplaceBack(reinterpret_cast<D2UnitStrc*>(&pRecord->pTarget));
        if (pSkillsTxt->nFlags27 & gInTownMask)
        {
            tSlot.bTakesPlayers = true;
            bTakesPlayers = true;
        }

        if (pSkillsTxt->nFlags27 & g_0000000141D996D4)
        {
            tSlot.bTakesOwnerPets = true;
            bTakesOwnerPets = true;
        }

        if (pStatesTxt->wGroup)
        {
            tSlot.nGroup = static_cast<short>(pStatesTxt->wGroup);
            bGroups = true;
        }
        else
        {
            const int nState = pSkillsTxt->wAuraState;
            tSlot.tValues.PushBack(nState);
        }
    }

    if (!tSlots.nSize)
    {
        return;
    }

    if (bGroups)
    {
        for (int nState = 0; nState < NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->tStates.nSize); ++nState)
        {
            const D2StatesTxt* pStatesTxt = DATATBLS_GetStatesTxtRecord(pGame->nDataSet, nState);
            if (!pStatesTxt || !pStatesTxt->wGroup)
            {
                continue;
            }

            for (AiPetEntry* pSlot = tSlots.pData, *pEnd = tSlots.pData + tSlots.nSize; pSlot != pEnd; ++pSlot)
            {
                if (pSlot->nGroup && static_cast<short>(pStatesTxt->wGroup) == pSlot->nGroup)
                {
                    const int nValue = nState;
                    pSlot->tValues.PushBack(nValue);
                }
            }
        }
    }

    unsigned int nTargeted = 0;
    for (AiPetEntry* pSlot = tSlots.pData, *pEnd = tSlots.pData + tSlots.nSize; pSlot != pEnd; ++pSlot)
    {
        if (!AIPET_IsInAnyState(pUnit, *pSlot))
        {
            ++nTargeted;
            *pSlot->ppTarget = pUnit;
        }
    }

    if (nTargeted != tSlots.nSize && bTakesPlayers && pOwner)
    {
        AiPetTargetSearch tSearch;
        tSearch.pSlots = &tSlots;
        tSearch.pSelf = pUnit;
        tSearch.pOwner = pOwner;
        tSearch.bTakesOwnerPets = bTakesOwnerPets;
        sub_0000000140506F90(pGame, pOwner, reinterpret_cast<void (*)(D2GameStrc*, D2UnitStrc*, void*)>(sub_00000001405D58A0_VisitPetTarget), &tSearch);
    }
}
