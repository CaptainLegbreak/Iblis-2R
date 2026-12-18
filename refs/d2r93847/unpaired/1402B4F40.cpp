// 0x00000001402B4F40  D2Client\src\Skills\SkillsWar.cpp
// Evaluate the skill formula and apply the pet callback to a selected pet type or the full roster.
#include "D2Assert.h"

struct D2UnitStrc;

struct D2SkillsTxt
{
    char _unk0x000[0x112];
    signed char nPetType;                                      // +0x112
    char _unk0x113[0x19C - 0x113];
    int nNextHitDelayCalc;                                        // +0x19C
};

struct D2DataTables
{
    char _unk0x0000[0x12E0];
    unsigned long long nPetTypeTxtRecordCount;                  // +0x12E0
};

unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataFlag, int nSkillId);   // 0x0000000140097790
int sub_00000001403B5160_EvaluateSkillCalc(unsigned char nDataFlag, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001403B5160
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
void sub_00000001402B49F0_PetCallback(D2UnitStrc* pOwner, D2UnitStrc* pPet, void* pContext);   // 0x00000001402B49F0
void sub_000000014013ADD0_ForPetsOfClass(D2UnitStrc* pUnit, void (*pfCallback)(D2UnitStrc*, D2UnitStrc*, void*), void* pContext, int nPetType, bool bCheck);   // 0x000000014013ADD0
void sub_000000014013AD40_ForAllPets(D2UnitStrc* pUnit, void (*pfCallback)(D2UnitStrc*, D2UnitStrc*, void*), void* pContext);   // 0x000000014013AD40

// Fog\include\Fog\NarrowCast.h: a checked conversion to a narrower type
template <typename To, typename From>
inline To NarrowCast(From nValue)
{
    const To nResult = static_cast<To>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<From>(nResult) == nValue && nResult >= 0);
    return nResult;
}

// 0x00000001402B4F40
int sub_00000001402B4F40_ClientDo(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const unsigned char nDataFlag = UNITS_GetDataSet(pUnit);
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(nDataFlag, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    auto tContext = [nSkillLevel, nSkillId, nValue = 0]() mutable -> int&
    {
        return nValue;
    };
    tContext() = sub_00000001403B5160_EvaluateSkillCalc(nDataFlag, pUnit, pSkillsTxtRecord->nNextHitDelayCalc, nSkillId, nSkillLevel);

    const int nPetType = pSkillsTxtRecord->nPetType;
    if (nPetType > 0 && nPetType < NarrowCast<int>(DATATBLS_GetDataTables(nDataFlag)->nPetTypeTxtRecordCount))
    {
        sub_000000014013ADD0_ForPetsOfClass(pUnit, sub_00000001402B49F0_PetCallback, &tContext, nPetType, true);
    }
    else
    {
        sub_000000014013AD40_ForAllPets(pUnit, sub_00000001402B49F0_PetCallback, &tContext);
    }
    return 1;
}



