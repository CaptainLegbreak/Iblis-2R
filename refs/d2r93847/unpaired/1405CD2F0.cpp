// 0x00000001405CD2F0  D2Game\src\Ai\AiThink4.cpp
// D2R-only AI init of the Terror AI (think 0x1405CD060): when the unit was spawned with a target
// (SKILLS_GetTargetUnit), remembers it as the AI's target (0x1405459A0) by kind (player 1, monster 2, missile 4)
// and id; other unit types are ignored.

struct D2GameStrc;
struct D2UnitStrc;

D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* game, D2UnitStrc* unit); // 0x000000014048FE20
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
void sub_00000001405459A0(D2UnitStrc* pMonster, int nKind, int nUnitId);   // 0x00000001405459A0

// 0x00000001405CD2F0
void sub_00000001405CD2F0(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
        return;

    int nKind;
    switch (UNITS_GetUnitType(pTarget))
    {
    case 0:
        nKind = 1;
        break;
    case 1:
        nKind = 2;
        break;
    case 3:
        nKind = 4;
        break;
    default:
        return;
    }

#line 257 "D2Game\\src\\Ai\\AiThink4.cpp"
    sub_00000001405459A0(pUnit, nKind, UNITS_GetUnitId(pTarget, __FILE__, __LINE__));
}
