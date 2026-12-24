struct D2GameStrc;
struct D2UnitStrc;
int sub_000000014038EDB0(D2GameStrc*, D2UnitStrc*, int); // 0x14038EDB0

// 0x14038EF30
int sub_000000014038EF30(D2GameStrc* game, D2UnitStrc* unit)
{
    return sub_000000014038EDB0(game, unit, 330);
}
