#include "D2Assert.h"
// Whether a unit may use a skill under the skill's restriction: 0 needs the unit outside the version's shape-shift
// state set (table +0x390), 2 needs it inside that set and in one of the skill's up to three listed states,
// anything else always may. False for a missing unit or skill.
struct D2DataTablesStrc
{
    char unk0x00[0x390];
    void* p390;                             // 0x390
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_0000000141E14C40[4];   // 0x0000000141E14C40

struct D2UnitStrc
{
    char aUnk00[0x1BD];
    unsigned char nTableVersion;            // 0x1BD
};
struct SkillsTxt_140290A90
{
    char aUnk000[0x2D0];
    unsigned char nRestrict;                // 0x2D0
    char aUnk2D1[1];
    short aStates[3];                       // 0x2D2
};

struct Unit_1402844D0;
int sub_000000014029D720(Unit_1402844D0* pUnit, void* pTable);   // 0x000000014029D720
// iblis: differs this caller tests only eax after the call (test eax,eax), so the result is read as an int here
unsigned int sub_000000014029D380(D2UnitStrc* pUnit, int nIndex);   // 0x000000014029D380

__forceinline int InShiftStates_140290A90(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->nTableVersion >= 1 && pUnit->nTableVersion <= 3);
    return sub_000000014029D720((Unit_1402844D0*)pUnit, g_0000000141E14C40[pUnit->nTableVersion].pDataTables->p390);
}

// 0x0000000140290A90
bool sub_0000000140290A90(D2UnitStrc* pUnit, const SkillsTxt_140290A90* pSkill)
{
    if (!pUnit || !pSkill)
        return false;
    switch (pSkill->nRestrict)
    {
    case 0:
        return !InShiftStates_140290A90(pUnit);
    case 1:
        return true;
    case 3:
        return true;
    case 2:
        if (!InShiftStates_140290A90(pUnit))
            return false;
        for (long long i = 0; i < 3; ++i)
        {
            const int nState = pSkill->aStates[i];
            if (nState < 0)
                return false;
            if (sub_000000014029D380(pUnit, nState))
                return true;
        }
        return false;
    }
    return true;
}
