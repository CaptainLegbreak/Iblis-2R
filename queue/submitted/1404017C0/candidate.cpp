struct Game;
struct Unit;
int ApplyEffect(Game*, Unit*, Unit*, int, int, int); // 0x1404831A0

// 0x1404017C0
int sub_00000001404017C0(Game* game, Unit* unit, Unit* target, int value)
{
    return ApplyEffect(game, unit, target, 124, value, 1);
}
