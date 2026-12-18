// 0x000000014042F990  D2Game\src\Skills\Skills.cpp  (D2R)
// Adapted from Iblis-Codex SKILLS_SrvSt01_Attack_LeftHandSwing (1.14d): the attack starts at the unit's frame bonus;
// a transformed unit (state mask 39) attacks through its transform skill; a bow or crossbow without ammo depletes.
struct D2GameStrc;
struct D2UnitStrc;

int sub_000000014034B760(D2UnitStrc* pUnit);   // 0x000000014034B760
void UNITS_SetCurrentSequenceFrame(D2UnitStrc* pUnit, int nFrame);   // 0x000000014034DA20
int STATES_CheckStateMaskOnUnit(D2UnitStrc* pUnit, int nStateMask);   // 0x0000000140336280
int sub_0000000140574900(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillLevel);   // 0x0000000140574900
int sub_00000001403B7490(D2UnitStrc* pUnit);   // 0x00000001403B7490
int sub_0000000140434D10(D2UnitStrc* pUnit);   // 0x0000000140434D10
void sub_000000014042BDE0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014042BDE0
void sub_000000014042BCB0(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014042BCB0

// 0x000000014042F990
int sub_000000014042F990(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    UNITS_SetCurrentSequenceFrame(pUnit, sub_000000014034B760(pUnit));
    if (STATES_CheckStateMaskOnUnit(pUnit, 39))
    {
        return sub_0000000140574900(pGame, pUnit, nSkillLevel);
    }

    if (!sub_00000001403B7490(pUnit) || sub_0000000140434D10(pUnit))
    {
        return 1;
    }

    sub_000000014042BDE0(pGame, pUnit);
    sub_000000014042BCB0(pGame, pUnit);
    return 0;
}
