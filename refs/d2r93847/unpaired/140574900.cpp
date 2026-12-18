// 0x0000000140574900  Source/D2Game/Skills/SkillDruid.cpp
// Adapted from Iblis-Codex SKILLS_AllocTransformSkillCombat (1.14d, Source/D2Game/SKILLS/SkillDruid.cpp) and D2MOO
// (MIT), with the damage record of the verified D2R strikes: a shapeshifted unit's attack sums the to-hit of every
// transform state's skill it has (and takes the last skill's hit class), then strikes. D2R walks the transform
// state list as a vector and looks the states up through the asserted states table.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2StatListStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x24D];
    unsigned char nHitClass;                         // +0x24D
};

using Size = unsigned long long;

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const Size* pValue, const Size* pSize);   // 0x0000000140075BF0

template<class Row> struct TxtVector
{
    const Row* pData;                                // +0x00
    Size nSize;                                      // +0x08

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

    const Row* begin() const { return pData; }
    const Row* end() const { return pData + nSize; }
};

struct D2StatesTxt
{
    char _unk0x00[0x44];
};

struct D2DataTables
{
    char _unk0x00[0x290];
    TxtVector<D2StatesTxt> tStates;                  // +0x290
    char _unk0x2A0[0x1C8];
    TxtVector<short> tTransformStates;               // +0x468
    char _unk0x478[0xD40];
    unsigned long long nSkillsTxtRecordCount;        // +0x11B8
};

struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator*, void*);
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator(); // 0x00000001412063C0

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};

struct DamageCallbackStorage
{
    union
    {
        unsigned char aInlineData[0x28];
        unsigned long long nTaggedObject;
    };

    __forceinline DamageCallbackStorage() : aInlineData{}
    {
        nTaggedObject = 1;
    }

    __forceinline DamageCallbackObject* GetObject()
    {
        if (nTaggedObject & 1)
            return reinterpret_cast<DamageCallbackObject*>(nTaggedObject & ~1ull);
        return reinterpret_cast<DamageCallbackObject*>(this);
    }

    __forceinline ~DamageCallbackStorage()
    {
        if (auto* pObject = GetObject())
        {
            pObject->~DamageCallbackObject();
            if (nTaggedObject & 1)
            {
                DamageAllocator* const pAllocator = FOG_GetAllocator();
                const auto pfFree = pAllocator->pVTable->pfFree;
                auto* const pAllocation = GetObject();
                pfFree(pAllocator, pAllocation);
            }
            nTaggedObject = 1;
        }
    }
};

struct DamageListEntry { int words[3]; };

struct DamageList
{
    DamageListEntry* pData;
    unsigned long long nSize;
    long long nCapacity;
    DamageListEntry aInline[16];

    __forceinline DamageList()
        : pData(aInline), nSize(0), nCapacity(-9223372036854775807LL + 15) {}

    __forceinline ~DamageList()
    {
        if (nCapacity >= 0)
        {
            void* const pAllocation = pData;
            DamageAllocator* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};

struct D2DamageStrc
{
    unsigned int dwHitFlags;
    unsigned short wResultFlags;
    unsigned short wExtra;
    int _unk0x08[4];
    int nTickCount;                                  // +0x18  (dwPhysDamage in Iblis-Codex; the verified tree's name)
    int dwEnDmgPct;                                  // +0x1C
    int _unk0x20[8];
    DamageList damageList;
    int _unk0x118[11];
    int nEffectParam;                                // +0x144  (dwHitClass in Iblis-Codex; the verified tree's name)
    bool bEffectEnabled;                             // +0x148
    unsigned char nConvType;                         // +0x149
    char _unk0x14A[0x2];
    int dwConvPct;                                   // +0x14C
    int _unk0x150[2];
    DamageCallbackStorage callback;
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState);   // 0x00000001402F5940
int STATLIST_GetStatValue(unsigned char nDataSet, D2StatListStrc* pStatList, int nStatId, unsigned short nLayer);   // 0x00000001402F5DF0
int SKILLS_GetToHitFactor(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140339040
unsigned short SUNITDMG_GetResultFlags(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nStatValue, bool bAlwaysHit, int nRangeOffset);   // 0x000000014044B720
void SUNITDMG_AllocCombat(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage, unsigned char nSrcDam);   // 0x000000014044B600

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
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

// 0x0000000140574900
int SKILLS_AllocTransformSkillCombat(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillLevel)
{
    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
    {
        return 1;
    }

    int nToHit = 0;
    unsigned char nSrcDam = 0x80;
    for (const short nState : DATATBLS_GetDataTables(pGame->nDataSet)->tTransformStates)
    {
        if (STATES_CheckState(pUnit, nState) && DATATBLS_GetStatesTxtRecord(pGame->nDataSet, nState))
        {
            D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pUnit, nState);
            if (pStatList)
            {
                const int nSkillId = STATLIST_GetStatValue(pGame->nDataSet, pStatList, 0x15E, 0);
                if (nSkillId >= 0 && nSkillId < NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nSkillsTxtRecordCount))
                {
                    nToHit += SKILLS_GetToHitFactor(pUnit, nSkillId, nSkillLevel);
                    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
                    if (pSkillsTxtRecord && pSkillsTxtRecord->nHitClass)
                    {
                        nSrcDam = pSkillsTxtRecord->nHitClass;
                    }
                }
            }
        }
    }

    D2DamageStrc damage = {};
    damage.wResultFlags = SUNITDMG_GetResultFlags(pGame, pUnit, pTarget, nToHit, false, 0);
    damage.nEffectParam = 1;
    SUNITDMG_AllocCombat(pGame, pUnit, pTarget, &damage, nSrcDam);
    return 1;
}
