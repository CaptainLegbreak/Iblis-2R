struct D2UnitStrc;

int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit); // 0x000000014034AB60

enum
{
    UNIT_MONSTER = 1,
    MONMODE_DEATH = 0,
    MONMODE_DEAD = 12
};

// 0x00000001403AF150
int MONSTERS_IsDead(D2UnitStrc* pUnit)
{
    if (UNITS_GetUnitType(pUnit) != UNIT_MONSTER)
        return 0;

    switch (UNITS_GetUnitMode(pUnit))
    {
    case MONMODE_DEATH:
    case MONMODE_DEAD:
        return 1;
    default:
        return 0;
    }
}
