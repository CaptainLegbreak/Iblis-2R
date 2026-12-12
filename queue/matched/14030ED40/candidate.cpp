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
UnitRecord* sub_0000000140078690(unsigned char, int); // 0x140078690
void sub_000000014030EB60(Game*, Unit*, UnitRecord*, int, Entry*); // 0x14030EB60

// 0x14030ED40
void sub_000000014030ED40(Unit* unit, Game* game)
{
    int id = -1;
    if (unit)
        id = unit->classId;
    UnitRecord* record = sub_0000000140078690(game->tableIndex, id);
    if (record) {
        for (int i = 0; i < 10; ++i)
            sub_000000014030EB60(game, unit, record, i, &record->entries[i]);
    }
}
