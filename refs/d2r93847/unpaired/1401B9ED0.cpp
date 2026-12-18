// 0x00000001401B9ED0  Source/D2Client/Unit/Missile.cpp
// Based on Iblis-Codex MISSILE_FreeMissileUnit (Source/D2Client/UNIT/Missile.cpp): frees the missile's stream, data,
// particle motion and graphics, in an act also its collision footprint and room link, then its path.
struct D2UnitStrc;
struct D2DrlgActStrc;
struct D2DynamicPathStrc;

extern D2DrlgActStrc* gpGlobal_007A0634;   // 0x0000000142A233B0

void sub_00000001403CBF20(D2UnitStrc* pMissile);   // 0x00000001403CBF20
void sub_00000001403BAB20(D2UnitStrc* pMissile);   // 0x00000001403BAB20
void sub_00000001401935D0(D2UnitStrc* pMissile);   // 0x00000001401935D0
void sub_0000000140153010(D2UnitStrc* pUnit);   // 0x0000000140153010
void sub_0000000140343210(D2UnitStrc* pUnit);   // 0x0000000140343210
void UNITROOM_RemoveUnitFromRoom(D2UnitStrc* hUnit);   // 0x000000014038EFE0
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
void sub_0000000140342BB0(D2DynamicPathStrc* pPath);   // 0x0000000140342BB0
void UNITS_SetDynamicPath(D2UnitStrc* pUnit, D2DynamicPathStrc* pPath);   // 0x000000014034EAE0

// 0x00000001401B9ED0
void MISSILE_FreeMissileUnit(D2UnitStrc* pMissile)
{
    sub_00000001403CBF20(pMissile);
    sub_00000001403BAB20(pMissile);
    sub_00000001401935D0(pMissile);
    sub_0000000140153010(pMissile);
    if (gpGlobal_007A0634)
    {
        sub_0000000140343210(pMissile);
        UNITROOM_RemoveUnitFromRoom(pMissile);
    }

    sub_0000000140342BB0(sub_000000014034AE80(pMissile));
    UNITS_SetDynamicPath(pMissile, nullptr);
}
