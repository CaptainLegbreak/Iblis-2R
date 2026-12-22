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
void SetStat(Unit*, int, int, int); // 0x140254410
// iblis: differs this unit's own view of the types; same registers and sizes

inline int GetStat25_1402DCDD0(Unit* unit)
{
    if (!unit)
        return 0;
    StatList* stats = unit->stats;
    if (!stats)
        return 0;
    StatRecord* record = sub_00000001400F94C0(unit->tableIndex, 25);
    if (!record)
        return 0;
    return GetTotal(stats, 25 << 16, record);
}

// Adds nAmount to the unit's stat 25.
struct Arg1_L { int v; };   // non-original wrapper of one argument
// 0x00000001402DCDD0
void sub_00000001402DCDD0(Unit* unit, Arg1_L a1_L)
{
    if (!a1_L.v)
        return;
    SetStat(unit, 25, GetStat25_1402DCDD0(unit) + a1_L.v, 0);
}
