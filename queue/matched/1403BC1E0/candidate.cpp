struct Game;
struct Unit {
    int type;
    volatile unsigned int classId;
    int id;
    int mode;
    unsigned char reserved[276];
    unsigned int flags;
};
int sub_00000001403BACE0(Unit*, Unit*); // 0x1403BACE0
struct MonsterSearch {
    unsigned char reserved[32];
    int radius;
    int padding;
    unsigned int classId;
    unsigned char unused[8];
    int count;
};

// 0x1403BC1E0
Unit* sub_00000001403BC1E0(Game*, Unit* origin, Unit* unit, MonsterSearch* search)
{
    if (!unit || unit->type != 1)
        return nullptr;
    unsigned int id = unit->classId;
    if (id == search->classId && !(unit->flags & 0x10000) && unit->mode != 0 && unit->mode != 12 &&
        sub_00000001403BACE0(origin, unit) <= search->radius)
        ++search->count;
    return nullptr;
}
