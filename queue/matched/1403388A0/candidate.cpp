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

int STATLIST_GetMaxLifeFromUnit(Unit*); // 0x14020FA50

// 0x1403388A0
unsigned char sub_00000001403388A0(Unit* unit)
{
    if (!unit)
        return 128;
    int value;
    {
        StatList* stats = unit->stats;
        if (!stats) {
            value = 0;
        } else {
            StatRecord* record = sub_00000001400DD5D0(unit->tableIndex, 6);
            if (!record)
                value = 0;
            else
                value = sub_000000014020BB70(stats, 6 << 16, record);
        }
    }
    int life = value >> 8;
    int maximum = STATLIST_GetMaxLifeFromUnit(unit) >> 8;
    if (maximum > 0 && life < maximum)
        return (life * 128) / maximum;
    return 128;
}
