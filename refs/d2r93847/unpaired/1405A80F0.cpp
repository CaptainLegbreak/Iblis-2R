struct D2GameStrc;
struct D2UnitStrc;

void sub_00000001405A8750(D2GameStrc* pGame, D2UnitStrc* pUnit, int nArg1, int nArg2, int nArg3, int nArg4);   // 0x00000001405A8750

// 0x00000001405A80F0
void sub_00000001405A80F0(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_00000001405A8750(pGame, pUnit, 0x23, 0x19, 0x7D, 1);
}
