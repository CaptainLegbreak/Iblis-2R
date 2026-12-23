struct StatList;
struct StatRecord;
struct Unit {
    unsigned char reserved[136];
    StatList* stats;
    unsigned char padding[301];
    unsigned char tableIndex;
};
StatRecord* sub_00000001400F94C0(unsigned char, int); // 0x1400F94C0
int GetTotal(StatList*, int, StatRecord*); // 0x140250F10
int STATLIST_GetMaxLifeFromUnit(Unit*); // 0x140256210
void SetStat(Unit* p,int stat,int value,unsigned short layer);   // 0x0000000140254410
void sub_00000001403C3040(Unit*);   // 0x00000001403C3040
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

inline int GetStat6_1403EE4A0(Unit* unit)
{
    if (!unit)
        return 0;
    StatList* stats = unit->stats;
    if (!stats)
        return 0;
    StatRecord* record = sub_00000001400F94C0(unit->tableIndex, 6);
    if (!record)
        return 0;
    return GetTotal(stats, 6 << 16, record);
}

// Raises the unit's stat 6 to the cap that 0x140256210 reports, flagging pChanged when it did, then refreshes the unit.
// 0x00000001403EE4A0
void sub_00000001403EE4A0(void* pUnused1, void* pUnused2, Unit* unit, bool* pChanged)
{
    int nValue = GetStat6_1403EE4A0(unit);
    int nMax = STATLIST_GetMaxLifeFromUnit(unit);
    if (nValue < nMax)
    {
        SetStat(unit, 6, nMax, 0);
        *pChanged = true;
    }
    sub_00000001403C3040(unit);
}
