// Based on Iblis-Codex SKILLS_SrvSt03_Unsummon (Skills.cpp) and D2MOO (MIT).
// D2R checks the pet's PetType.txt flags (bit 3: can be unsummoned) through the CmnAccess.h accessor of
// queue/matched/14013A4F0, and stores the target's GUID in the used skill.
#include "D2Assert.h"

struct D2PetTypeTxt
{
    unsigned char pad0000[0x4];
    unsigned char nFlags04;                          // +0x04
    unsigned char pad0005[0xC3];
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
    BlzVector<D2PetTypeTxt> tPetTypes;
};

D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90
// iblis: differs the callers pass the data set as a byte (movzx ecx), as the verified 0x1400975B0 declares it

struct D2GameStrc
{
    unsigned char pad0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2UnitStrc;

struct D2SkillStrc
{
    unsigned char pad0x00[0x30];
    int nTargetGUID;                                 // +0x30
};

extern const unsigned int gdwBitMasks[];   // 0x0000000141D996D0

D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
D2UnitStrc* AIGENERAL_GetAiOwner(D2UnitStrc* pUnit);   // 0x00000001404A53C0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char*, int);   // 0x000000014034A330
int sub_00000001404FF3B0_FindPetType(D2UnitStrc* pPlayer, int nPetId);   // 0x00000001404FF3B0
D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40

static __forceinline D2PetTypeTxt* DATATBLS_GetPetTypeTxtRecord(unsigned char nDataSet, int nPetType)
{
    D2DataTablesStrc* pTables = DATATBLS_GetDataTables(nDataSet);
#line 1623 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(nPetType >= 0 && static_cast<unsigned long long>(nPetType) < pTables->tPetTypes.size());
    if (nPetType < 0 || static_cast<unsigned long long>(nPetType) >= pTables->tPetTypes.size())
        return nullptr;
    return &pTables->tPetTypes[nPetType];
}

// 0x000000014042FD50
int SKILLS_SrvSt03_Unsummon(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget || UNITS_GetUnitType(pTarget) != 1 || UNITS_GetUnitType(pUnit) != 0 || AIGENERAL_GetAiOwner(pTarget) != pUnit)
    {
        return 0;
    }

#line 2376 "D2Game\\src\\Skills\\Skills.cpp"
    const int nPetType = sub_00000001404FF3B0_FindPetType(pUnit, UNITS_GetUnitId(pTarget, __FILE__, __LINE__));
    D2PetTypeTxt* pPetTypeTxtRecord = DATATBLS_GetPetTypeTxtRecord(pGame->nDataSet, nPetType);
    if (!pPetTypeTxtRecord || !(pPetTypeTxtRecord->nFlags04 & gdwBitMasks[3]))
    {
        return 0;
    }

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return 0;
    }

#line 2395 "D2Game\\src\\Skills\\Skills.cpp"
    pSkill->nTargetGUID = UNITS_GetUnitId(pTarget, __FILE__, __LINE__);
    return 1;
}
