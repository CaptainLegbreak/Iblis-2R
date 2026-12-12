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

// 0x1401AA3D0
void sub_00000001401AA3D0(Unit* unit, int, int active)
{
    if (!active || (unit && unit->mode == 3))
        return;
    int level;
    if (!unit || !unit->stats) {
        level = 0;
    } else {
        StatList* stats = unit->stats;
        StatRecord* record = sub_00000001400F94C0(unit->tableIndex, 12);
        if (!record)
            level = 0;
        else
            level = sub_0000000140250F10(stats, 12 << 16, record);
    }
    sub_00000001401AA0D0(unit, 195, level >> 1);
}
