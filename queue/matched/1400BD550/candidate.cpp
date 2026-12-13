struct SkillsTxt_1400BD550
{
    unsigned char pad00[0x24];
    unsigned char nFlags24;                          // 0x24
};

struct Skill_1400BD550
{
    SkillsTxt_1400BD550* pSkillsTxt;                 // 0x00
};

struct SkillList_1400BD550
{
    unsigned char pad00[0x18];
    Skill_1400BD550* pUsedSkill;                     // 0x18
};

struct Unit_1400BD550
{
    int nUnitType;                                   // 0x00
    unsigned char pad04[0x0C - 0x04];
    int nMode;                                       // 0x0C
    unsigned char pad10[0x100 - 0x10];
    SkillList_1400BD550* pSkills;                    // 0x100
    unsigned char pad108[0x124 - 0x108];
    unsigned int dwFlagEx;                           // 0x124
};

void sub_00000001400EFC40(int nEvent, Unit_1400BD550* pUnit, void* pArg, int nValue);   // 0x00000001400EFC40

// Raises event 7 for a player whose current mode is an action, unless the
// skill in use sets flag 0x10 or the unit has extended flag 0x10000.
// 0x00000001400BD550
void sub_00000001400BD550(Unit_1400BD550* pUnit)
{
    if (!pUnit || pUnit->nUnitType != 0)
        return;

    int nMode = pUnit->nMode;
    switch (nMode)
    {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6:
    case 10: case 12: case 17: case 19:
        return;
    case 13:
        if (pUnit->pSkills && pUnit->pSkills->pUsedSkill && pUnit->pSkills->pUsedSkill->pSkillsTxt
            && (pUnit->pSkills->pUsedSkill->pSkillsTxt->nFlags24 & 0x10))
            return;
        break;
    default:
        break;
    }

    if (pUnit->dwFlagEx & 0x10000)
        return;
    if (nMode == 0 || nMode == 17)
        return;
    sub_00000001400EFC40(7, pUnit, 0, 1);
}
