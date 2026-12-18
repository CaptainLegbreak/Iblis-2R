// 0x0000000140572270  Source/D2Game/Skills/SkillAss.cpp
// D2R-only server start function 64 (skills.txt srvstfunc), used by Bind Demon: the skill starts only on a
// player or monster target, with neither the caster nor the target in town.

struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;

D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int sub_00000001402F0750(D2ActiveRoomStrc* pRoom);   // 0x00000001402F0750
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0

// 0x0000000140572270
int sub_0000000140572270(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (pTarget && !sub_00000001402F0750(UNITS_GetRoom(pUnit)) && !sub_00000001402F0750(UNITS_GetRoom(pTarget)))
    {
        switch (UNITS_GetUnitType(pTarget))
        {
        case 0:
        case 1:
            return 1;
        }
    }

    return 0;
}
