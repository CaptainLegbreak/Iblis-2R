// 0x000000014034F950  Source/D2Common/Units/Units.cpp
// Reads the first flag (bCanUseVelocityModifierByPassiveSkill) of the anim-mode modulator record for a player or
// monster mode. Shape after Iblis-Codex's UNITS_AnimModeAllowsAnimSpeed (Source/D2Common/UNITS/Units.cpp).

struct D2UnitStrc;

struct D2AnimModeModulatorStrc
{
    int bCanUseVelocityModifierByPassiveSkill;
    int bCanUseVelocityModifier;
    int bCanUseSkillAttackRate;
    int bCanUseAttackRate;
    int bAllowAnimSpeed;
};

extern D2AnimModeModulatorStrc gaPlayerModesAnimModulators[];           // 0x0000000141D003C0
extern D2AnimModeModulatorStrc gaMonModesAnimModulators[];              // 0x0000000141D00550
extern D2AnimModeModulatorStrc gaMonModesAnimModulatorsExpansion[];     // 0x0000000141D00690

// 0x000000014034F950
int sub_000000014034F950_CanUseVelocityModifierByPassiveSkill(D2UnitStrc* pUnit, int nUnitType, int nClassId, int nAnimMode)
{
    switch (nUnitType)
    {
    case 0:
        return gaPlayerModesAnimModulators[nAnimMode].bCanUseVelocityModifierByPassiveSkill;
    case 1:
    {
        D2AnimModeModulatorStrc* pAnimModeModulators;
        if (nClassId < 0x19A)
        {
            pAnimModeModulators = &gaMonModesAnimModulators[nAnimMode];
        }
        else
        {
            pAnimModeModulators = &gaMonModesAnimModulatorsExpansion[nAnimMode];
        }

        return pAnimModeModulators->bCanUseVelocityModifierByPassiveSkill;
    }
    }

    return 0;
}
