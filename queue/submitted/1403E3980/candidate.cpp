struct Game;
struct Unit;
int sub_0000000140378850(Game*, Unit*); // 0x140378850
void sub_00000001403E1E20(Game*, Unit*); // 0x1403E1E20

// 0x1403E3980
int sub_00000001403E3980(Game* game, Unit* unit)
{
    if (sub_0000000140378850(game, unit) == 2) {
        sub_00000001403E1E20(game, unit);
        return 2;
    }
    return 1;
}
