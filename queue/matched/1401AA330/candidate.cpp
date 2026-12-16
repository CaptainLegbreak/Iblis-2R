struct StatList;
struct StatRecord;
struct Unit {
    unsigned char reserved[12];
    int mode;
    unsigned char gap[76];
    int frameCount;
    int currentFrame;
    unsigned char extra[36];
    StatList* stats;
    unsigned char padding[301];
    unsigned char tableIndex;
};
StatRecord* sub_00000001400F94C0(unsigned char, int); // 0x1400F94C0
int sub_0000000140250F10(StatList*, int, StatRecord*); // 0x140250F10

void sub_00000001401AA0D0(Unit*, int, int); // 0x1401AA0D0

inline int GetStatLevel_1401AA330(Unit* unit)
{
    StatList* stats = unit->stats;
    if (!stats)
        return 0;
    StatRecord* record = sub_00000001400F94C0(unit->tableIndex, 12);
    if (!record)
        return 0;
    return sub_0000000140250F10(stats, 12 << 16, record);
}

// While the unit is in mode 3 and its current frame has not reached 2 while the frame count has, applies stat 195
// at half of the unit's stat 12 level.
// 0x1401AA330
void sub_00000001401AA330(Unit* unit, int, int active)
{
    if (!active)
        return;
    if (unit && unit->mode == 3 && (unit->currentFrame & ~0xFF) < 0x200 && (unit->frameCount & ~0xFF) >= 0x200)
    {
        sub_00000001401AA0D0(unit, 195, GetStatLevel_1401AA330(unit) >> 1);
    }
}
