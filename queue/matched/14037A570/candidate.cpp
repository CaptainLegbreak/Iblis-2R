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

struct Game {
    unsigned char reserved[262];
    unsigned char tableIndex;
};
int ITEMS_GetFileIndex(Unit*); // 0x14022CEE0

// 0x14037A570
bool sub_000000014037A570(Game* game, Unit*, Unit* item)
{
    int stat = ITEMS_GetFileIndex(item);
    if (!sub_00000001400DD5D0(game->tableIndex, stat) || !item)
        return false;
    StatList* stats = item->stats;
    if (!stats)
        return false;
    StatRecord* record = sub_00000001400DD5D0(item->tableIndex, 71);
    if (record && sub_000000014020BB70(stats, 71 << 16, record))
        return true;
    return false;
}
