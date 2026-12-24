struct StatList;
struct StatRecord;
struct Record_1400DD5D0;
struct Unit {
    unsigned char reserved[136];
    StatList* stats;
    unsigned char padding[301];
    unsigned char tableIndex;
};
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char nVersion, int nId); // 0x1400DD5D0
int sub_000000014020BB70(StatList*, int, StatRecord*); // 0x14020BB70
int STATLIST_GetMaxLifeFromUnit(Unit*); // 0x14020FA50
void STATLIST_SetUnitStat(Unit* p,int stat,int value,unsigned short layer);   // 0x000000014020E5D0
struct Unit_14020EC20;
unsigned char sub_0000000140377370(Unit_14020EC20* unit);   // 0x0000000140377370

// 0x140377470
void sub_0000000140377470(void* pUnused1, void* pUnused2, Unit* unit, bool* pChanged)
{
    int value;
    if (!unit) {
        value = 0;
    } else {
        StatList* stats = unit->stats;
        if (!stats) {
            value = 0;
        } else {
            Record_1400DD5D0* record = sub_00000001400DD5D0(unit->tableIndex, 6);
            if (!record)
                value = 0;
            else
                value = sub_000000014020BB70(stats, 6 << 16, (StatRecord*)record);
        }
    }
    int maximum = STATLIST_GetMaxLifeFromUnit(unit);
    if (value < maximum) {
        STATLIST_SetUnitStat(unit, 6, maximum, 0);
        *pChanged = true;
    }
    if (sub_0000000140377370((Unit_14020EC20*)unit))
        *pChanged = true;
}
