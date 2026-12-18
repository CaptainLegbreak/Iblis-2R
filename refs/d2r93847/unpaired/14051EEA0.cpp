#include "D2Assert.h"

struct D2UnitStrc;

struct D2SkillsTxt
{
    unsigned char pad0[0xA0];
    short nTargetState;
};

struct D2DataTables
{
    unsigned char pad0[0x298];
    unsigned long long nStates;
};

struct D2MonPetRecord
{
    unsigned char pad0[0x40];
    int nEntry;
};

int STATLIST_GetUnitAlignment(D2UnitStrc*);                          // 0x00000001402F4190
D2DataTables* DATATBLS_GetDataTables(unsigned char);                  // 0x0000000140300A90
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
int UNITS_GetUnitType(D2UnitStrc*);                              // 0x000000014034B9D0
bool sub_000000014034C730(D2UnitStrc*, bool, int, int, bool);       // 0x000000014034C730
bool sub_000000014038E870(D2UnitStrc*, unsigned int);               // 0x000000014038E870
unsigned int MONSTERS_GetHirelingAct(D2UnitStrc* pUnit);   // 0x00000001403AF240
D2MonPetRecord* GetMonPetRecordForUnit(D2UnitStrc*);

// 0x000000014051EEA0
bool sub_000000014051EEA0(D2UnitStrc* pCaster, D2UnitStrc* pTarget, D2SkillsTxt* pSkill)
{
    if (!pSkill || pSkill->nTargetState < 0)
        return false;

    const unsigned long long nStates = DATATBLS_GetDataTables(UNITS_GetDataSet(pCaster))->nStates;
    const int nStatesInt = static_cast<int>(nStates);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nStatesInt) == nStates && nStatesInt >= 0);

    if (pSkill->nTargetState >= nStatesInt
        || UNITS_GetUnitType(pTarget) != 1
        || STATLIST_GetUnitAlignment(pTarget) != 0
        || sub_000000014038E870(pTarget, 0x600))
        return false;

    D2MonPetRecord* pRecord = GetMonPetRecordForUnit(pTarget);
    if (!pRecord || pRecord->nEntry == -1 || MONSTERS_GetHirelingAct(pTarget))
        return false;

    if (!sub_000000014034C730(pTarget, true, 0, 0, false))
        return false;

    return true;
}
