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
StatRecord* sub_00000001400DD5D0(unsigned char, int); // 0x1400DD5D0
int sub_000000014020BB70(StatList*, int, StatRecord*); // 0x14020BB70

void sub_000000014016C7E0(Unit*, int, int); // 0x14016C7E0

inline int GetStatLevel_14016CA40(Unit* unit)
{
    StatList* stats = unit->stats;
    if (!stats)
        return 0;
    StatRecord* record = sub_00000001400DD5D0(unit->tableIndex, 12);
    if (!record)
        return 0;
    return sub_000000014020BB70(stats, 12 << 16, record);
}

// While the unit is in mode 3 and its current frame has not reached 2 while the frame count has, applies stat 195
// at half of the unit's stat 12 level.
// 0x14016CA40
void sub_000000014016CA40(Unit* unit, int, int active)
{
    if (!active)
        return;
    if (unit && unit->mode == 3 && (unit->currentFrame & ~0xFF) < 0x200 && (unit->frameCount & ~0xFF) >= 0x200)
    {
        sub_000000014016C7E0(unit, 195, GetStatLevel_14016CA40(unit) >> 1);
    }
}
