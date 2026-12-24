struct Game;
struct Unit;
int UpdateQuest(Game*, Unit*, Unit*, short, int); // 0x1403BD860

// 0x1403BDA10
int sub_00000001403BDA10(Game* game, Unit* unit, Unit* target, int value)
{
    return UpdateQuest(game, unit, target, 2, value);
}
