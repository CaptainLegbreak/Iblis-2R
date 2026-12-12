struct Game {
    unsigned char reserved[262];
    unsigned char tableIndex;
};
struct MonsterStats {
    unsigned char reserved[240];
    unsigned char flags;
};
struct Unit {
    int type;
    int classId;
    int id;
    int mode;
};
struct ModeChange {
    unsigned char reserved[8];
    Unit* unit;
};
MonsterStats* sub_000000014006CB50(unsigned char, int); // 0x14006CB50
void sub_0000000140378920(Game*, Unit*, int); // 0x140378920

// 0x1403E39D0
int sub_00000001403E39D0(Game* game, ModeChange* change)
{
    Unit* unit = change->unit;
    if (unit && unit->mode && unit->mode != 12) {
        MonsterStats* stats = sub_000000014006CB50(game->tableIndex, unit->classId);
        int flag = stats ? stats->flags & 8 : 0;
        if (!flag)
            return 0;
        sub_0000000140378920(game, unit, 3);
    }
    return 1;
}
