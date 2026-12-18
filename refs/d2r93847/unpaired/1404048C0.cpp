struct D2GameStrc;
struct D2UnitStrc;

D2GameStrc* SUNIT_GetGameFromUnit(D2UnitStrc* pUnit);   // 0x000000014048FF00
void sub_0000000140488C70(D2GameStrc* pGame);   // 0x0000000140488C70

// 0x00000001404048C0
void sub_00000001404048C0(void* pUnused, D2UnitStrc* pUnit)
{
    if (D2GameStrc* pGame = SUNIT_GetGameFromUnit(pUnit))
    {
        sub_0000000140488C70(pGame);
    }
}
