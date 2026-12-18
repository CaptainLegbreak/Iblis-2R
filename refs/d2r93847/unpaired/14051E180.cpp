#include "D2Assert.h"

// Classic records and alignment interfaces cross-checked with D2MOO (MIT).
struct D2UnitStrc;
struct D2GameStrc
{
    unsigned char pad0[0x106];
    unsigned char nTableSet;
};

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

using Size = unsigned long long;
bool D2_ReportSizeComparison(D2DetailedAssertSite*, const Size*, const Size*);  // 0x0000000140075BF0

namespace
{
struct D2SkillsTxt
{
    unsigned char pad0[0xa2];
    short nAuraState;
    unsigned char pad1[0x248];
};

struct D2SkillsVector
{
    D2SkillsTxt* pData;
    Size nSize;

    __forceinline D2SkillsTxt* Get(Size n)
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
        return pData + n;
    }
};

struct D2DataTables
{
    unsigned char pad0[0x11b0];
    D2SkillsVector skills;
};

__forceinline D2SkillsTxt* GetSkillRecord(D2DataTables* pTables, Size nSkillId)
{
#line 1012 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(nSkillId < pTables->skills.nSize);

    if (nSkillId >= pTables->skills.nSize)
        return nullptr;

    return pTables->skills.Get(nSkillId);
}

}

int STATLIST_GetUnitAlignment(D2UnitStrc*);  // 0x00000001402F4190
D2DataTables* DATATBLS_GetDataTables(unsigned char);  // 0x0000000140300A90
void STATES_ToggleState(D2UnitStrc*, int, int);  // 0x00000001403354C0
void sub_00000001403355A0(D2UnitStrc*, int, int);  // 0x00000001403355A0
int UNITS_GetUnitId(D2UnitStrc*, const char*, int);  // 0x000000014034A330
int UNITS_GetUnitType(D2UnitStrc*);  // 0x000000014034B9D0
void UNITS_SetTargetUnit(D2UnitStrc*, D2UnitStrc*);  // 0x000000014034E0C0
void sub_000000014034E190(D2UnitStrc*, unsigned int, int);  // 0x000000014034E190
void sub_00000001404371E0(D2UnitStrc*);  // 0x00000001404371E0
void SUNIT_SetAlignment(D2UnitStrc*, unsigned char, int);  // 0x000000014048E600
void sub_00000001404A5800(D2GameStrc*, D2UnitStrc*, int, int, int, int);  // 0x00000001404A5800
void sub_00000001404A5C80(D2UnitStrc*, D2UnitStrc*);  // 0x00000001404A5C80
void sub_00000001405449A0(D2UnitStrc*);  // 0x00000001405449A0
void sub_0000000140597380(D2UnitStrc*, int);  // 0x0000000140597380

// 0x000000014051E180
void sub_000000014051E180(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pDemon)
{
    sub_00000001404371E0(pDemon);
    const int nOwnerType = UNITS_GetUnitType(pOwner);
#line 776 "D2Game\\src\\Skills\\SkillWar.cpp"
    const int nOwnerId = UNITS_GetUnitId(pOwner, __FILE__, __LINE__);
    sub_00000001404A5800(pGame, pDemon, nOwnerId, nOwnerType, 0, 0);
    sub_0000000140597380(pDemon, 1);
    sub_00000001404A5C80(pOwner, pDemon);
    sub_000000014034E190(pDemon, 0x80000000u, 1);
    SUNIT_SetAlignment(pDemon, 2, 1);
#line 784 "D2Game\\src\\Skills\\SkillWar.cpp"
    D2_ASSERT(STATLIST_GetUnitAlignment(pDemon) == 2);
    sub_00000001405449A0(pDemon);
    UNITS_SetTargetUnit(pDemon, nullptr);

    D2SkillsTxt* pSkill = GetSkillRecord(DATATBLS_GetDataTables(pGame->nTableSet), 382);
    if (!pSkill)
        return;

    const int nAuraState = pSkill->nAuraState;
    if (nAuraState >= 0)
    {
        STATES_ToggleState(pDemon, nAuraState, 1);
        sub_00000001403355A0(pDemon, nAuraState, 1);
    }
}

