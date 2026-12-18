struct D2GameStrc;
struct D2UnitStrc;

void sub_00000001405A8750(D2GameStrc* pGame, D2UnitStrc* pUnit, int nArg1, int nArg2, int nArg3, int nArg4);   // 0x00000001405A8750

// 0x00000001405A8340
void sub_00000001405A8340(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_00000001405A8750(pGame, pUnit, 0x69, 1, 2, 0);
}
