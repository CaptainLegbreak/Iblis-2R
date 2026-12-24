struct StatList;
struct StatRecord;
struct Unit {
    unsigned char reserved[136];
    StatList* stats;
    unsigned char padding[301];
    unsigned char tableIndex;
};
StatRecord* sub_00000001400DD5D0(unsigned char, int); // 0x1400DD5D0
int GetTotal(StatList*, int, StatRecord*); // 0x14020BB70
void SetStat(Unit*, int, int, int); // 0x14020E5D0
// iblis: differs this unit's own view of the types; same registers and sizes

inline int GetStat25_140295040(Unit* unit)
{
    if (!unit)
        return 0;
    StatList* stats = unit->stats;
    if (!stats)
        return 0;
    StatRecord* record = sub_00000001400DD5D0(unit->tableIndex, 25);
    if (!record)
        return 0;
    return GetTotal(stats, 25 << 16, record);
}

// Adds nAmount to the unit's stat 25.
struct Arg1_L { int v; };   // non-original wrapper of one argument
// 0x0000000140295040
void sub_0000000140295040(Unit* unit, Arg1_L a1_L)
{
    if (!a1_L.v)
        return;
    SetStat(unit, 25, GetStat25_140295040(unit) + a1_L.v, 0);
}
