// Skills.cpp: swaps the skill list's pointer at +0x20 for pValue and returns the old one (null without a unit or a
// skill list). Written from the disassembly.

struct D2UnitStrc;

struct D2SkillListStrc
{
    char _unk0x00[0x20];
    void* p20;                                       // +0x20
};

D2SkillListStrc* UNITS_GetSkillList(D2UnitStrc* pUnit);   // 0x000000014034B6E0

// 0x000000014033EE70
void* sub_000000014033EE70(D2UnitStrc* pUnit, void* pValue)
{
    if (pUnit)
    {
        D2SkillListStrc* pSkillList = UNITS_GetSkillList(pUnit);
        if (pSkillList)
        {
            void* pOld = pSkillList->p20;
            pSkillList->p20 = pValue;
            return pOld;
        }
    }

    return nullptr;
}
