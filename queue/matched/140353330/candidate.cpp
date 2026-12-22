struct StatList;
struct StatRecord;
struct Unit {
    int type;
    unsigned char padding0[8];
    int mode;
    unsigned char reserved[120];
    StatList* stats;
    unsigned char padding[301];
    unsigned char tableIndex;
};
StatRecord* sub_00000001400F94C0(unsigned char, int); // 0x1400F94C0
int sub_0000000140250F10(StatList*, int, StatRecord*); // 0x140250F10

struct Game;
void UNITS_ChangeAnimMode(Unit*, int); // 0x14027F320

// 0x140353330
int sub_0000000140353330(Game*, Unit* unit, int, int action)
{
    if (action != 1)
        return 3;
    if (!unit || unit->type || unit->mode != 2)
        return 0;
    int value;
    {
        StatList* stats = unit->stats;
        if (!stats) {
            value = 0;
        } else {
            StatRecord* record = sub_00000001400F94C0(unit->tableIndex, 10);
            if (!record)
                value = 0;
            else
                value = sub_0000000140250F10(stats, 10 << 16, record);
        }
    }
    if (value)
        UNITS_ChangeAnimMode(unit, 3);
    return 0;
}
