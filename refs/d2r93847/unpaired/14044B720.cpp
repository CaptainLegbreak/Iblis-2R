// 0x000000014044B720  Source/D2Game/Unit/SUnitDmg.cpp
// Adapted from Iblis-Codex SUNITDMG_GetResultFlags (1.14d, Source/D2Game/UNIT/SUnitDmg.cpp) and D2MOO (MIT):
// the result flags of a melee attack: range, to-hit roll, then block/dodge/avoid. D2R adds an always-hit argument
// (skips the roll's verdict and the block), two debug-log hooks and a global that makes every player attack hit.
struct D2GameStrc;
struct D2UnitStrc;

extern bool g_0000000142AAEAA4;   // 0x0000000142AAEAA4

void sub_0000000140427D10(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender);   // 0x0000000140427D10
void sub_0000000140428710(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender);   // 0x0000000140428710
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
int sub_000000014048E460(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014048E460
int sub_0000000140588990(D2UnitStrc* pUnit);   // 0x0000000140588990
int sub_000000014034AA90(D2UnitStrc* pUnit);   // 0x000000014034AA90
int sub_0000000140348650(D2UnitStrc*, D2UnitStrc*, int, int);   // 0x0000000140348650
int sub_000000014044BA60(D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nStatValue, int nUnused);   // 0x000000014044BA60
int SUNITDMG_ApplyBlockOrDodge(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int bAvoid, int bBlock);   // 0x000000014044B930
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0

// 0x000000014044B720
unsigned short SUNITDMG_GetResultFlags(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nStatValue, bool bAlwaysHit, int nRangeOffset)
{
    unsigned short nFlags = 0;
    if (!pAttacker || !pDefender)
    {
        return 0;
    }

    sub_0000000140427D10(pGame, pAttacker, pDefender);
    if (UNITS_GetUnitType(pAttacker) != 0 && UNITS_GetUnitType(pAttacker) != 1)
    {
        return 0;
    }

    if (UNITS_GetUnitType(pDefender) != 0 && UNITS_GetUnitType(pDefender) != 1)
    {
        return 0;
    }

    if (!sub_000000014048E460(pGame, pAttacker, pDefender))
    {
        return 0;
    }

    switch (UNITS_GetUnitType(pDefender))
    {
    case 0:
        if (UNITS_GetUnitMode(pDefender) == 3)
        {
            nFlags = 1;
        }
        break;
    case 1:
        if (!sub_0000000140588990(pDefender))
        {
            return 0;
        }
        break;
    }

    nRangeOffset += sub_000000014034AA90(pAttacker);
    if (!sub_0000000140348650(pAttacker, pDefender, nRangeOffset, 0))
    {
        sub_0000000140428710(pGame, pAttacker, pDefender);
        return 0;
    }

    if (!nFlags)
    {
        if (sub_000000014044BA60(pAttacker, pDefender, nStatValue, 0) || bAlwaysHit)
        {
            nFlags = 1;
        }
    }

    if ((nFlags & 1) && !bAlwaysHit)
    {
        const int nBlock = SUNITDMG_ApplyBlockOrDodge(pGame, pAttacker, pDefender, 0, 1);
        if (nBlock & 2)
        {
            nFlags |= 0x100;
        }

        if (nBlock & 4)
        {
            nFlags |= 0x80;
        }

        if (nBlock & 0x10)
        {
            nFlags |= 0x8000;
        }

        if (nBlock & 1)
        {
            nFlags |= 0x10;
        }

        if (nBlock)
        {
            nFlags &= 0xFFFE;
        }
    }

    if ((nFlags & 0x10) && !bAlwaysHit)
    {
        nFlags &= 0xFFFE;
    }

    if (nFlags & 1)
    {
        if (!STATES_CheckState(pDefender, 54))
        {
            nFlags |= 4;
        }
    }

    if (g_0000000142AAEAA4 && UNITS_GetUnitType(pAttacker) == 0)
    {
        nFlags |= 1;
    }

    return nFlags;
}
