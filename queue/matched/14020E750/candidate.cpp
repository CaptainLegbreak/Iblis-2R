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

// 0x14020E750
int sub_000000014020E750(Unit* unit, int stat, unsigned short layer)
{
    if (!unit)
        return 0;
    StatList* stats = unit->stats;
    if (!stats)
        return 0;
    StatRecord* record = sub_00000001400DD5D0(unit->tableIndex, stat);
    if (!record)
        return 0;
    return sub_000000014020BB70(stats, (stat << 16) + static_cast<unsigned short>(layer), record);
}
