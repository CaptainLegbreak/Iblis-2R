struct Game;
struct Unit;
struct QuestFlags { int reserved; int flags; };

void sub_0000000140333350(Game*, Unit*, Unit*); // 0x140333350
QuestFlags* sub_00000001403331D0(Unit*, Unit*); // 0x1403331D0
void sub_00000001403335F0(Game*, Unit*, Unit*, int, int); // 0x1403335F0
void sub_0000000140313450(void*, void*); // 0x140313450

// 0x1403BD860
int UpdateQuest(Game* game, Unit* player, Unit* target, short flag, int value)
{
    sub_0000000140333350(game, player, target);
    sub_0000000140333350(game, target, player);
    QuestFlags* record = sub_00000001403331D0(player, target);
    unsigned short mask = static_cast<unsigned short>(flag);
    int current = 0;
    if (player != target && record) current = record->flags & mask;
    if (current != value)
        sub_00000001403335F0(game, player, target, mask, value);
    sub_0000000140313450(player, target);
    sub_0000000140313450(target, player);
    return 1;
}


