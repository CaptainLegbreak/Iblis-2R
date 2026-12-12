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

// 0x140254590
int sub_0000000140254590(Unit* unit, int stat, unsigned short layer)
{
    if (!unit)
        return 0;
    StatList* stats = unit->stats;
    if (!stats)
        return 0;
    StatRecord* record = sub_00000001400F94C0(unit->tableIndex, stat);
    if (!record)
        return 0;
    return sub_0000000140250F10(stats, (stat << 16) + static_cast<unsigned short>(layer), record);
}
