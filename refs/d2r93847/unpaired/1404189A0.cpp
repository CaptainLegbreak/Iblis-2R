// D2R-only: forwards (game, unit) to the Player.cpp helper at 0x140424F30 (it sends the unit's client message
// 0x62 with argument 6) and returns 0.
struct D2GameStrc;
struct D2UnitStrc;

void sub_0000000140424F30(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140424F30

// 0x00000001404189A0
int sub_00000001404189A0(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_0000000140424F30(pGame, pUnit);
    return 0;
}
