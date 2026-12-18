// 0x0000000140566170  Source/D2Game/Skills/Skills.cpp
// Based on Iblis-Codex SKILLS_CurseStateCallback_BasicAura (Source/D2Game/SKILLS/Skills.cpp): clears the state, and the
// no-mana-regen state (85) with it, then refreshes the passive skills and the vitals.
struct D2UnitStrc;
struct D2StatListStrc;
struct D2GameStrc;

void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
void D2GAME_RefreshPassiveSkills(D2UnitStrc* pUnit);   // 0x00000001404388B0
void SKILLS_ClampVitalsAndUpdateAnimRate(D2UnitStrc* pUnit);   // 0x0000000140439070

// 0x0000000140566170
void SKILLS_CurseStateCallback_BasicAura(D2GameStrc* pGame, D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList)
{
    STATES_ToggleState(pUnit, nState, 0);
    if (STATES_CheckState(pUnit, 85))
    {
        STATES_ToggleState(pUnit, 85, 0);
    }

    D2GAME_RefreshPassiveSkills(pUnit);
    SKILLS_ClampVitalsAndUpdateAnimRate(pUnit);
}
