// Iblis-Codex's body (and D2MOO's) UNITS_GetAnimStatBasePercentage (1.14d 0x00621740, Units.cpp; D2MOO is MIT).
// A "faster X" stat (attack, hit recovery, cast, block, run/walk) with diminishing returns: base * v / (base + v).
// D2R reads the stat without checking the unit's stat list first.

struct D2UnitStrc;

struct D2UnitAnimModeStatBasePercentageStrc
{
    int bHasBasePercentage;
    int nBasePercentage;
    int nStatId;
};

extern const D2UnitAnimModeStatBasePercentageStrc gaAnimModeStatBasePercentage[5];   // 0x0000000141D00B60

int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5C60

// 0x00000001403516C0
int UNITS_GetAnimStatBasePercentage(D2UnitStrc* pUnit, int nStat)
{
    const int nValue = STATLIST_UnitGetItemStatOrSkillStatValue(pUnit, gaAnimModeStatBasePercentage[nStat].nStatId, 0);
    switch (gaAnimModeStatBasePercentage[nStat].bHasBasePercentage)
    {
    case 1:
        if (nValue)
        {
            return nValue * gaAnimModeStatBasePercentage[nStat].nBasePercentage / (nValue + gaAnimModeStatBasePercentage[nStat].nBasePercentage);
        }
        break;
    }

    return nValue;
}
