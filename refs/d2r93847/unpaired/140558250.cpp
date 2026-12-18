struct D2GameStrc;
struct D2UnitStrc;
int sub_0000000140434D10(D2UnitStrc*); // 0x0000000140434D10
void sub_000000014042BDE0(D2GameStrc*, D2UnitStrc*); // 0x000000014042BDE0
void sub_000000014042BCB0(D2GameStrc*, D2UnitStrc*); // 0x000000014042BCB0
// 0x0000000140558250
int SKILLAMA_CheckAndRefreshWeaponQuantity(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!sub_0000000140434D10(pUnit))
    {
        sub_000000014042BDE0(pGame, pUnit);
        sub_000000014042BCB0(pGame, pUnit);
        return 0;
    }
    return 1;
}
