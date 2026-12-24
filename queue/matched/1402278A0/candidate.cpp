struct StatList;
struct StatRecord;
struct Unit {
    int type;
    unsigned char reserved[132];
    StatList* stats;
    unsigned char padding[301];
    unsigned char tableIndex;
};
StatRecord* sub_00000001400DD5D0(unsigned char, int); // 0x1400DD5D0
int sub_000000014020BB70(StatList*, int, StatRecord*); // 0x14020BB70

int sub_0000000140227820(Unit*); // 0x140227820

// 0x1402278A0
int sub_00000001402278A0(Unit* unit)
{
    int value;
    if (unit->type != 4 || sub_0000000140227820(unit) != 4)
        return -1;
    {
        StatList* stats = unit->stats;
        if (!stats) {
            value = 0;
        } else {
            StatRecord* record = sub_00000001400DD5D0(unit->tableIndex, 14);
            if (!record)
                value = 0;
            else
                value = sub_000000014020BB70(stats, 14 << 16, record);
        }
    }
    if (value < 100)
        return 0;
    if (value < 500)
        return 1;
    return 2 + (value >= 5000);
}
