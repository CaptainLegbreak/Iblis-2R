// 0x00000001405D6870  D2Game\src\Ai\AiPet.cpp
// D2R-only (pets). What kind of target a unit is for a pet's AI: 5 a player, 4 a monster that 0x1403AEFF0 or
// 0x1403B0250 picks out, 3, 2 or 1 by the monster's type flags (2, 8, 4), else 0.

struct D2UnitStrc;

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int MONSTERS_GetBossFlag(void* pGame, D2UnitStrc* pUnit);   // 0x00000001403AEFF0
int MONSTERS_IsPrimeEvil(D2UnitStrc* pUnit);   // 0x00000001403B0250
bool sub_000000014038E870_HasTypeFlag(D2UnitStrc* pUnit, unsigned short nFlag);   // 0x000000014038E870

// 0x00000001405D6870
int sub_00000001405D6870_GetTargetKind(D2UnitStrc* pUnit)
{
    if (!UNITS_GetUnitType(pUnit))
    {
        return 5;
    }

    if (MONSTERS_GetBossFlag(nullptr, pUnit) || MONSTERS_IsPrimeEvil(pUnit))
    {
        return 4;
    }

    if (sub_000000014038E870_HasTypeFlag(pUnit, 2))
    {
        return 3;
    }

    if (sub_000000014038E870_HasTypeFlag(pUnit, 8))
    {
        return 2;
    }

    if (!sub_000000014038E870_HasTypeFlag(pUnit, 4))
    {
        return 0;
    }
    return 1;
}
