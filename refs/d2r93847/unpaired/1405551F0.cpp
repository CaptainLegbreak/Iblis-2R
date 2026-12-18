struct D2GameStrc;
struct D2UnitStrc;
struct D2StatListStrc;

D2GameStrc* SUNIT_GetGameFromUnit(D2UnitStrc* pUnit); // 0x000000014048FF00
void sub_0000000140588670(D2GameStrc* pGame, D2UnitStrc* pUnit, int nArg, int nState); // 0x0000000140588670
int sub_000000014034C2C0(D2UnitStrc* pUnit); // 0x000000014034C2C0
int sub_0000000140335B30(D2UnitStrc* pUnit, int nState); // 0x0000000140335B30
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet); // 0x00000001403354C0
void sub_0000000140350B40(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140350B40
void sub_0000000140438970(D2UnitStrc* pUnit); // 0x0000000140438970

// 0x00000001405551F0
void SKILLS_RemoveSelfBuffState(D2StatListStrc*, D2UnitStrc* pUnit, int nState)
{
    sub_0000000140588670(SUNIT_GetGameFromUnit(pUnit), pUnit, 1, nState);
    if (!sub_000000014034C2C0(pUnit) || !sub_0000000140335B30(pUnit, nState))
    {
        STATES_ToggleState(pUnit, nState, 0);
#line 406 "D2Game\\src\\Skills\\SkillSor.cpp"
        sub_0000000140350B40(pUnit, __FILE__, __LINE__);
        sub_0000000140438970(pUnit);
    }
}
