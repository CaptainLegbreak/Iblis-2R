struct D2GameStrc;
struct D2UnitStrc;
int sub_00000001403E7350(D2GameStrc*, D2UnitStrc*, int); // 0x1403E7350

// 0x1403E7500
int sub_00000001403E7500(D2GameStrc* game, D2UnitStrc* unit)
{
    return sub_00000001403E7350(game, unit, 369);
}
