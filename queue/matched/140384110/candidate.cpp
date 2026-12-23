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

int STATLIST_GetMaxLifeFromUnit(Unit*); // 0x140256210

// 0x140384110
unsigned char sub_0000000140384110(Unit* unit)
{
    if (!unit)
        return 128;
    int value;
    {
        StatList* stats = unit->stats;
        if (!stats) {
            value = 0;
        } else {
            StatRecord* record = sub_00000001400F94C0(unit->tableIndex, 6);
            if (!record)
                value = 0;
            else
                value = sub_0000000140250F10(stats, 6 << 16, record);
        }
    }
    int life = value >> 8;
    int maximum = STATLIST_GetMaxLifeFromUnit(unit) >> 8;
    if (maximum > 0 && life < maximum)
        return (life * 128) / maximum;
    return 128;
}
