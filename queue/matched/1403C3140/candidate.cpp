struct StatList;
struct StatRecord;
struct Record_1400F94C0;
struct Unit {
    unsigned char reserved[136];
    StatList* stats;
    unsigned char padding[301];
    unsigned char tableIndex;
};
Record_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nId); // 0x1400F94C0
int sub_0000000140250F10(StatList*, int, StatRecord*); // 0x140250F10
int STATLIST_GetMaxLifeFromUnit(Unit*); // 0x140256210
void STATLIST_SetUnitStat(Unit* p,int stat,int value,unsigned short layer);   // 0x0000000140254410
struct Unit_140254A60;
unsigned char sub_00000001403C3040(Unit_140254A60* unit);   // 0x00000001403C3040

// 0x1403C3140
void sub_00000001403C3140(void* pUnused1, void* pUnused2, Unit* unit, bool* pChanged)
{
    int value;
    if (!unit) {
        value = 0;
    } else {
        StatList* stats = unit->stats;
        if (!stats) {
            value = 0;
        } else {
            Record_1400F94C0* record = sub_00000001400F94C0(unit->tableIndex, 6);
            if (!record)
                value = 0;
            else
                value = sub_0000000140250F10(stats, 6 << 16, (StatRecord*)record);
        }
    }
    int maximum = STATLIST_GetMaxLifeFromUnit(unit);
    if (value < maximum) {
        STATLIST_SetUnitStat(unit, 6, maximum, 0);
        *pChanged = true;
    }
    if (sub_00000001403C3040((Unit_140254A60*)unit))
        *pChanged = true;
}
