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

// 0x1403CEFE0
bool sub_00000001403CEFE0(Unit* unit, int threshold)
{
    int value;
    if (!unit) {
        value = 0;
    } else {
        StatList* stats = unit->stats;
        if (!stats) {
            value = 0;
        } else {
            StatRecord* record = sub_00000001400F94C0(unit->tableIndex, 210);
            if (!record)
                value = 0;
            else
                value = sub_0000000140250F10(stats, 210 << 16, record);
        }
    }
    return value >= threshold;
}
