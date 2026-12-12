struct Game;
struct Unit;
int ApplyEffect(Game*, Unit*, Unit*, int, int, int); // 0x1404831A0

// 0x140401790
int sub_0000000140401790(Game* game, Unit* unit, Unit* target, int value)
{
    return ApplyEffect(game, unit, target, 124, value, 0);
}
