struct Game;
struct Unit;
int UpdateQuest(Game*, Unit*, Unit*, short, int); // 0x1403BD860

// 0x1403BDA30
int sub_00000001403BDA30(Game* game, Unit* unit, Unit* target, int value)
{
    return UpdateQuest(game, unit, target, 4, value);
}
