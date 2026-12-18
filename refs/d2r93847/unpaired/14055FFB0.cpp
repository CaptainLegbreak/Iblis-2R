struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc*, D2UnitStrc*); // 0x000000014048FE20
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x000000014034B440
int sub_00000001402F0750(D2ActiveRoomStrc*); // 0x00000001402F0750
int sub_000000014033A4F0_IsCorpseSelectable(D2UnitStrc*, unsigned char); // 0x000000014033A4F0

// 0x000000014055FFB0
int SKILLNEC_CheckCorpseTarget(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (pTarget && !sub_00000001402F0750(UNITS_GetRoom(pTarget)))
        return sub_000000014033A4F0_IsCorpseSelectable(pTarget, 0);
    return 0;
}
