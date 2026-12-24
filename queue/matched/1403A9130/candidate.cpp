struct Game;
struct Unit;
int ApplyEffect(Game*, Unit*, Unit*, int, int, int); // 0x140437B40

// 0x1403A9130
int sub_00000001403A9130(Game* game, Unit* unit, Unit* target, int value)
{
    return ApplyEffect(game, unit, target, 124, value, 1);
}
