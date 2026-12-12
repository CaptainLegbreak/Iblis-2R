struct Game {
    unsigned char reserved[262];
    unsigned char tableIndex;
    unsigned char padding[105];
    unsigned int frame;
};
struct Unit {
    int type;
    int classId;
};
struct UnitRecord {
    unsigned char reserved[80];
    int minDelay;
};
UnitRecord* sub_0000000140078690(unsigned char, int); // 0x140078690
bool sub_0000000140290F30(Unit*, unsigned int); // 0x140290F30
void sub_0000000140336780(Game*, Unit*, int, unsigned int, int, int, int); // 0x140336780

// 0x1403B0170
void sub_00000001403B0170(Game* game, Unit* unit, int delay)
{
    UnitRecord* record = sub_0000000140078690(game->tableIndex, !unit ? 0xFFFFFFFFu : unit->classId);
    if (record && record->minDelay > delay)
        delay = record->minDelay;
    unsigned int frame = game->frame + delay;
    if (sub_0000000140290F30(unit, frame))
        sub_0000000140336780(game, unit, 12, frame, 0, 0, 0);
}
