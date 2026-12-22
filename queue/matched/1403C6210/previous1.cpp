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

struct Game {
    unsigned char reserved[262];
    unsigned char tableIndex;
};
int sub_0000000140273B40(Unit*); // 0x140273B40

// 0x1403C6210
bool sub_00000001403C6210(Game* game, Unit*, Unit* item)
{
    int stat = sub_0000000140273B40(item);
    if (!sub_00000001400F94C0(game->tableIndex, stat) || !item)
        return false;
    StatList* stats = item->stats;
    if (!stats)
        return false;
    StatRecord* record = sub_00000001400F94C0(item->tableIndex, 71);
    if (record && sub_0000000140250F10(stats, 71 << 16, record))
        return true;
    return false;
}
