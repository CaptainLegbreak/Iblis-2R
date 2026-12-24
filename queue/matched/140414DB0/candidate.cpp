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
void STATLIST_SetUnitStat(Unit* p,int stat,int value,unsigned short layer);   // 0x000000014020E5D0

// 0x140414DB0
int sub_0000000140414DB0(Unit* unit, int amount)
{
    if (amount <= 0)
        return 0;
    int value;
    if (!unit) {
        value = 0;
    } else {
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
    int maximum = STATLIST_GetMaxLifeFromUnit(unit);
    value += amount;
    if (value > maximum) {
        amount += maximum - value;
        value = maximum;
    }
    STATLIST_SetUnitStat(unit, 6, value, 0);
    return amount;
}
