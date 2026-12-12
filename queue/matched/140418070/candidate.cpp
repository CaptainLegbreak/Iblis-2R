struct Game;
struct Unit;
struct QuestArgs {
    int id;
    unsigned char reserved[7];
    unsigned char first;
    unsigned char second;
};
int ApplyQuest(Game*, Unit*, int, int, int); // 0x1404280A0

// 0x140418070
int sub_0000000140418070(Game* game, Unit* unit, QuestArgs* args)
{
    return ApplyQuest(game, unit, args->id, args->second, args->first);
}
