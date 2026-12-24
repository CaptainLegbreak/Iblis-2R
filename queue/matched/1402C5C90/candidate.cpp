struct Game {
    unsigned char reserved[262];
    unsigned char tableIndex;
};
struct Unit {
    int type;
    int classId;
};
struct Entry {
    int id;
    int value;
};
struct UnitRecord {
    unsigned char reserved[96];
    Entry entries[10];
};
UnitRecord* sub_000000014006E750(unsigned char, int); // 0x14006E750
void sub_00000001402C5AB0(Game*, Unit*, UnitRecord*, int, Entry*); // 0x1402C5AB0

// 0x1402C5C90
void sub_00000001402C5C90(Unit* unit, Game* game)
{
    int id = -1;
    if (unit)
        id = unit->classId;
    UnitRecord* record = sub_000000014006E750(game->tableIndex, id);
    if (record) {
        for (int i = 0; i < 10; ++i)
            sub_00000001402C5AB0(game, unit, record, i, &record->entries[i]);
    }
}
