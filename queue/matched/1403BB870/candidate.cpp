struct Game;
struct Unit {
    int type;
    int classId;
    int id;
    int mode;
    unsigned char reserved[276];
    unsigned int flags;
};
int sub_00000001403BACE0(Unit*, Unit*); // 0x1403BACE0
int sub_000000014032E420(Game*, Unit*, Unit*, bool); // 0x14032E420
struct MonsterSearch {
    Unit* nearest;
    unsigned char reserved[16];
    int distance;
    int padding;
    int radius;
    unsigned char unused[16];
    int count;
};

// 0x1403BB870
Unit* sub_00000001403BB870(Game* game, Unit* origin, Unit* unit, MonsterSearch* search)
{
    if (origin == unit || !unit || unit->type != 1 || (unit->flags & 0x10000) || !unit->mode || unit->mode == 12)
        return nullptr;
    int distance = sub_00000001403BACE0(origin, unit);
    if (distance < search->radius && !sub_000000014032E420(game, origin, unit, true)) {
        ++search->count;
        if (distance < search->distance) {
            search->nearest = unit;
            search->distance = distance;
        }
    }
    return nullptr;
}
