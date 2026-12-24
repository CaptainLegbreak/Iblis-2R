struct Game;
struct Unit;
struct QuestArgs {
    int id;
    unsigned char reserved[7];
    unsigned char first;
    unsigned char second;
};
int ApplyQuest(Game*, Unit*, int, int, int); // 0x1403D0020

// 0x1403BFA80
int sub_00000001403BFA80(Game* game, Unit* unit, QuestArgs* args)
{
    return ApplyQuest(game, unit, args->id, args->second, args->first);
}
