struct StatList;
struct StatRecord;
struct Unit {
    unsigned char reserved[136];
    StatList* stats;
    unsigned char padding[301];
    unsigned char tableIndex;
};
StatRecord* sub_00000001400F94C0(unsigned char, int); // 0x1400F94C0
int sub_0000000140250F10(StatList*, int, StatRecord*); // 0x140250F10

int sub_0000000140250EA0(StatList*, int, StatRecord*); // 0x140250EA0

// 0x140256330
int sub_0000000140256330(Unit* unit)
{
    if (!unit)
        return 0;
    StatRecord* record = sub_00000001400F94C0(unit->tableIndex, 73);
    if (!record)
        return 0;
    StatList* stats = unit->stats;
    if (!stats || !sub_0000000140250EA0(stats, 73 << 16, record))
        return 0;
    record = sub_00000001400F94C0(unit->tableIndex, 73);
    if (!record)
        return 0;
    return sub_0000000140250F10(stats, 73 << 16, record);
}
