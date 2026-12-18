#include "D2Assert.h"
#include "D2R/Structs.h"

// Clears the unit's reference without freeing the list.
// 0x0000000140348950
void UNITS_ClearSkillList(D2UnitStrc* pUnit)
{
#line 1386 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    pUnit->pSkills = nullptr;
}

