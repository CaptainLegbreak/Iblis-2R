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

// 0x1403833A0
bool sub_00000001403833A0(Unit* unit, int threshold)
{
    int value;
    if (!unit) {
        value = 0;
    } else {
        StatList* stats = unit->stats;
        if (!stats) {
            value = 0;
        } else {
            StatRecord* record = sub_00000001400DD5D0(unit->tableIndex, 210);
            if (!record)
                value = 0;
            else
                value = sub_000000014020BB70(stats, 210 << 16, record);
        }
    }
    return value >= threshold;
}
