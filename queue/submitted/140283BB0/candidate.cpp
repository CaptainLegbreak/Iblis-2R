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

// 0x140283BB0
int sub_0000000140283BB0(Unit* unit)
{
    int value;
    if (!unit) {
        value = 0;
    } else {
        StatList* stats = unit->stats;
        if (!stats) {
            value = 0;
        } else {
            StatRecord* record = sub_00000001400F94C0(unit->tableIndex, 12);
            if (!record)
                value = 0;
            else
                value = sub_0000000140250F10(stats, 12 << 16, record);
        }
    }
    return value * 10000;
}
