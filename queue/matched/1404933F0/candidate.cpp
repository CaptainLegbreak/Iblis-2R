struct Game;
struct Unit;
int sub_00000001404130C0(Unit*, Unit*); // 0x1404130C0
int sub_0000000140464220(Unit*, Unit*); // 0x140464220

// 0x1404933F0
Unit* sub_00000001404933F0(Game*, Unit* origin, Unit* unit)
{
    if (sub_0000000140464220(origin, unit) && static_cast<unsigned int>(sub_00000001404130C0(origin, unit)) <= 25)
        return unit;
    return nullptr;
}
