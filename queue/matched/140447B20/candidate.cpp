struct Game;
struct Unit;
int sub_00000001403BACE0(Unit*, Unit*); // 0x1403BACE0
int sub_0000000140418A80(Unit*, Unit*); // 0x140418A80

// 0x140447B20
Unit* sub_0000000140447B20(Game*, Unit* origin, Unit* unit)
{
    if (sub_0000000140418A80(origin, unit) && static_cast<unsigned int>(sub_00000001403BACE0(origin, unit)) <= 25)
        return unit;
    return nullptr;
}
