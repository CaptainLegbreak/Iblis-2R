#include "D2Assert.h"
// Whether a unit may use a skill under the skill's restriction: 0 needs the unit outside the version's shape-shift
// state set (table +0x390), 2 needs it inside that set and in one of the skill's up to three listed states,
// anything else always may. False for a missing unit or skill.
struct D2DataTablesStrc
{
    char unk0x00[0x358];
    void* p390;                             // 0x390
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct D2UnitStrc
{
    char aUnk00[0x1BD];
    unsigned char tableIndex;            // 0x1BD
};
struct SkillsTxt_140249B40
{
    char aUnk000[0x2D0];
    unsigned char nRestrict;                // 0x2D0
    char aUnk2D1[1];
    short aStates[3];                       // 0x2D2
};

struct Unit_14023D4E0;
int sub_0000000140255A00(Unit_14023D4E0* pUnit, void* pTable);   // 0x0000000140255A00
// iblis: differs this caller tests only eax after the call (test eax,eax), so the result is read as an int here
unsigned int sub_0000000140255660(D2UnitStrc* pUnit, int nIndex);   // 0x0000000140255660

__forceinline int InShiftStates_140249B40(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->tableIndex >= 1 && pUnit->tableIndex <= 3);
    return sub_0000000140255A00((Unit_14023D4E0*)pUnit, g_aDataTables[pUnit->tableIndex].pDataTables->p390);
}

// 0x0000000140249B40
bool sub_0000000140249B40(D2UnitStrc* pUnit, const SkillsTxt_140249B40* pSkill)
{
    if (!pUnit || !pSkill)
        return false;
    switch (pSkill->nRestrict)
    {
    case 0:
        return !InShiftStates_140249B40(pUnit);
    case 1:
        return true;
    case 3:
        return true;
    case 2:
        if (!InShiftStates_140249B40(pUnit))
            return false;
        for (long long i = 0; i < 3; ++i)
        {
            const int nState = pSkill->aStates[i];
            if (nState < 0)
                return false;
            if (sub_0000000140255660(pUnit, nState))
                return true;
        }
        return false;
    }
    return true;
}
