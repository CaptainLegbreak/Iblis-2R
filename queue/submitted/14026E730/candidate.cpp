struct StatList;
struct StatRecord;
struct Unit {
    int type;
    unsigned char reserved[132];
    StatList* stats;
    unsigned char padding[301];
    unsigned char tableIndex;
};
StatRecord* sub_00000001400F94C0(unsigned char, int); // 0x1400F94C0
int sub_0000000140250F10(StatList*, int, StatRecord*); // 0x140250F10

int sub_000000014026E6D0(Unit*); // 0x14026E6D0

// 0x14026E730
int sub_000000014026E730(Unit* unit)
{
    int value;
    if (unit->type != 4 || sub_000000014026E6D0(unit) != 4)
        return -1;
    {
        StatList* stats = unit->stats;
        if (!stats) {
            value = 0;
        } else {
            StatRecord* record = sub_00000001400F94C0(unit->tableIndex, 14);
            if (!record)
                value = 0;
            else
                value = sub_0000000140250F10(stats, 14 << 16, record);
        }
    }
    if (value < 100)
        return 0;
    if (value < 500)
        return 1;
    return 2 + (value >= 5000);
}
