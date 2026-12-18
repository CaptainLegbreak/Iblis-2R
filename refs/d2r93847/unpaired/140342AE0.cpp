struct D2UnitStrc;
struct D2SkillStrc;

struct D2DynamicPathStrc
{
    unsigned char pad0[0x40];
    D2UnitStrc* pUnit;
    unsigned char pad48[4];
    int nVelocityChange;
    unsigned char pad50[0x50];
    int dwVelocity;
    unsigned char padA4[4];
    int dwMaxVelocity;
};

D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit); // 0x000000014034BA40
int SKILLS_GetFlags(D2SkillStrc* pSkill); // 0x000000014033CC00

// Adapted from D2MOO's classic PATH_SetVelocity (MIT), with the 3.3 skill guard.
// 0x0000000140342AE0
void PATH_SetVelocity(D2DynamicPathStrc* pPath, int nVelocity)
{
    if (!pPath)
        return;

    if (pPath->pUnit)
    {
        D2SkillStrc* pSkill = UNITS_GetUsedSkill(pPath->pUnit);
        if (pSkill && (SKILLS_GetFlags(pSkill) & (1 << 12)))
            return;
    }

    if (nVelocity != pPath->dwVelocity)
        pPath->nVelocityChange = 15;

    pPath->dwVelocity = nVelocity;
    pPath->dwMaxVelocity = nVelocity;
}

