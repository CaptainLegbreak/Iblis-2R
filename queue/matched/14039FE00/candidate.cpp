struct Game {
    unsigned char reserved[262];
    unsigned char tableIndex;
};
struct StatRecord;
struct StatList {
    unsigned char reserved[28];
    int flags;
    int state;
    int unused;
    int ownerId;
    int ownerClass;
    unsigned char padding[56];
    StatList* previous;
    unsigned char extra[96];
    StatList* last;
};
struct Unit {
    int type;
    int classId;
    int id;
    int mode;
    unsigned char reserved[120];
    StatList* stats;
    unsigned char padding[148];
    unsigned int flags;
};
StatRecord* sub_00000001400F94C0(unsigned char, int); // 0x1400F94C0
int sub_0000000140250EA0(StatList*, int, StatRecord*); // 0x140250EA0

// 0x14039FE00
int sub_000000014039FE00(Game* game, Unit* owner, Unit* player)
{
    if (!player || player->type || (player->flags & 0x10000) || !player->mode || player->mode == 17)
        return 0;
    int id = !owner ? -1 : owner->id;
    int classId = !owner ? -1 : owner->classId;
    StatList* stats = player->stats;
    if (!stats || stats->flags >= 0)
        return 0;
    for (StatList* list = stats->last; list; list = list->previous) {
        if (list->state == 231 && list->ownerId == id && list->ownerClass == classId) {
            StatRecord* record = sub_00000001400F94C0(game->tableIndex, 84);
            return record ? sub_0000000140250EA0(list, 84 << 16, record) : 0;
        }
    }
    return 0;
}
