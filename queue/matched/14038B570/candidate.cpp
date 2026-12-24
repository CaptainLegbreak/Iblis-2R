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
MonsterStats* sub_0000000140067150(unsigned char, int); // 0x140067150
void sub_000000014032D230(Game*, Unit*, int); // 0x14032D230

// 0x14038B570
int sub_000000014038B570(Game* game, ModeChange* change)
{
    Unit* unit = change->unit;
    if (unit && unit->mode && unit->mode != 12) {
        MonsterStats* stats = sub_0000000140067150(game->tableIndex, unit->classId);
        int flag = stats ? stats->flags & 8 : 0;
        if (!flag)
            return 0;
        sub_000000014032D230(game, unit, 3);
    }
    return 1;
}
