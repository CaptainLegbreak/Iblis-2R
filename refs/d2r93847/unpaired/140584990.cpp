// 0x0000000140584990  D2Game\src\Skills\SkillItem.cpp
// Iblis-Codex SKILLITEM_EventFunc29_RestInPeace (1.14d 0x005C0770): the struck unit gets the Rest in Peace state.

struct D2GameStrc;
struct D2UnitStrc;
struct D2DamageStrc;

enum D2C_States
{
    STATE_RESTINPEACE = 172,
};

void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bOn);   // 0x00000001403354C0

// 0x0000000140584990
int SKILLITEM_EventFunc29_RestInPeace(D2GameStrc* pGame, int nEvent, D2UnitStrc* pAttacker, D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel)
{
    if (pAttacker && pUnit)
    {
        STATES_ToggleState(pUnit, STATE_RESTINPEACE, 1);
        return 1;
    }

    return 0;
}
