struct Game;
struct Unit {
    int type;
    int classId;
    int id;
    int mode;
    unsigned char reserved[276];
    unsigned int flags;
};
int sub_00000001404130C0(Unit*, Unit*); // 0x1404130C0
struct MonsterCounts {
    bool seen704;
    bool seen705;
    bool seen709;
    int count712;
    int others;
    int count711;
    int count731To733;
    int radius;
};

// 0x1404155A0
Unit* sub_00000001404155A0(Game*, Unit* origin, Unit* unit, MonsterCounts* counts)
{
    if (!unit || unit->type != 1 || (unit->flags & 0x10000) || !unit->mode || unit->mode == 12)
        return nullptr;
    if (sub_00000001404130C0(origin, unit) > counts->radius)
        return nullptr;
    int id = unit->classId;
    if (id == 704)
        counts->seen704 = true;
    else if (id == 705)
        counts->seen705 = true;
    else if (id == 709)
        counts->seen709 = true;
    else if (id == 711)
        ++counts->count711;
    else if (id == 712)
        ++counts->count712;
    else if (static_cast<unsigned int>(id) - 731u > 2u) {
        ++counts->others;
        return nullptr;
    } else {
        ++counts->count731To733;
    }
    return nullptr;
}
