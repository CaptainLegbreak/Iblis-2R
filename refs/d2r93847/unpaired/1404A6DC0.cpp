// 0x00000001404A6DC0  Source/D2Game/Ai/AiTactics.cpp
// D2R-only (AI tactics): the unit's last attacker (0x14048FD20) when it is still a valid target: a player not dead
// (mode 0 or 17), or a monster not dead (mode 0 or 12) that 0x14048E460 accepts; otherwise none.
struct D2GameStrc;
struct D2UnitStrc;

D2UnitStrc* sub_000000014048FD20(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FD20
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
int sub_000000014048E460(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget); // 0x000000014048E460

// 0x00000001404A6DC0
D2UnitStrc* sub_00000001404A6DC0(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2UnitStrc* pAttacker = sub_000000014048FD20(pGame, pUnit);
    if (!pAttacker)
    {
        return nullptr;
    }

    switch (UNITS_GetUnitType(pAttacker))
    {
    case 0:
    {
        const unsigned int nMode = UNITS_GetUnitMode(pAttacker);
        if (nMode == 0 || nMode == 17)
        {
            return nullptr;
        }
        return pAttacker;
    }
    case 1:
    {
        const unsigned int nMode = UNITS_GetUnitMode(pAttacker);
        if (nMode == 0 || nMode == 12 || !sub_000000014048E460(pGame, pUnit, pAttacker))
        {
            return nullptr;
        }
        return pAttacker;
    }
    default:
        return nullptr;
    }
}
