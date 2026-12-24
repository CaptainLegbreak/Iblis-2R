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
StatRecord* sub_00000001400DD5D0(unsigned char, int); // 0x1400DD5D0
int sub_000000014020BB70(StatList*, int, StatRecord*); // 0x14020BB70

struct Game;
void UNITS_ChangeAnimMode(Unit*, int); // 0x140238380

// 0x140308100
int sub_0000000140308100(Game*, Unit* unit, int, int action)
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
            StatRecord* record = sub_00000001400DD5D0(unit->tableIndex, 10);
            if (!record)
                value = 0;
            else
                value = sub_000000014020BB70(stats, 10 << 16, record);
        }
    }
    if (value)
        UNITS_ChangeAnimMode(unit, 3);
    return 0;
}
