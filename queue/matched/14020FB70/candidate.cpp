struct StatList;
struct StatRecord;
struct Unit {
    unsigned char reserved[136];
    StatList* stats;
    unsigned char padding[301];
    unsigned char tableIndex;
};
StatRecord* sub_00000001400DD5D0(unsigned char, int); // 0x1400DD5D0
int sub_000000014020BB70(StatList*, int, StatRecord*); // 0x14020BB70

int sub_000000014020BB00(StatList*, int, StatRecord*); // 0x14020BB00

// 0x14020FB70
int sub_000000014020FB70(Unit* unit)
{
    if (!unit)
        return 0;
    StatRecord* record = sub_00000001400DD5D0(unit->tableIndex, 73);
    if (!record)
        return 0;
    StatList* stats = unit->stats;
    if (!stats || !sub_000000014020BB00(stats, 73 << 16, record))
        return 0;
    record = sub_00000001400DD5D0(unit->tableIndex, 73);
    if (!record)
        return 0;
    return sub_000000014020BB70(stats, 73 << 16, record);
}
