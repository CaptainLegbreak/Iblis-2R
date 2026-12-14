struct Game;
struct Unit;
struct QuestFlags { int reserved; int flags; };

void sub_000000014037EBD0(Game*, Unit*, Unit*); // 0x14037EBD0
QuestFlags* sub_000000014037EA50(Unit*, Unit*); // 0x14037EA50
void sub_000000014037EE70(Game*, Unit*, Unit*, int, int); // 0x14037EE70
void sub_000000014035E6A0(void*, void*); // 0x14035E6A0

// 0x140415E70
int UpdateQuest(Game* game, Unit* player, Unit* target, short flag, int value)
{
    sub_000000014037EBD0(game, player, target);
    sub_000000014037EBD0(game, target, player);
    QuestFlags* record = sub_000000014037EA50(player, target);
    unsigned short mask = static_cast<unsigned short>(flag);
    int current = 0;
    if (player != target && record) current = record->flags & mask;
    if (current != value)
        sub_000000014037EE70(game, player, target, mask, value);
    sub_000000014035E6A0(player, target);
    sub_000000014035E6A0(target, player);
    return 1;
}


