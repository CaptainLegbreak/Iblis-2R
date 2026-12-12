struct Game;
struct Unit;
int UpdateQuest(Game*, Unit*, Unit*, short, int); // 0x140415E70

// 0x140416020
int sub_0000000140416020(Game* game, Unit* unit, Unit* target, int value)
{
    return UpdateQuest(game, unit, target, 2, value);
}
