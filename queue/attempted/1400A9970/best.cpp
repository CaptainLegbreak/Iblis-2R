struct Unit;
struct Grid;
struct GridInfo;
struct Inventory {
    unsigned int signature;
    unsigned char reserved[60];
    Unit* cursor;
};

extern GridInfo g_GridInfo; // 0x1418A6950
Grid* sub_000000014023E110(Inventory*, int, GridInfo*); // 0x14023E110
int sub_000000014023E300(Inventory* inventory, Unit* item, unsigned int nPage, int nX, int nY, int nFlags); // 0x14023E300

// 0x00000001400A9970
int sub_00000001400A9970(Inventory* inventory, Unit* item, unsigned int nPage)
{
    if (!item || !inventory)
        return 0;
    if (inventory->signature == 0x1020304)
    {
        if (nPage > 12)
            return 0;
        sub_000000014023E110(inventory, 0, &g_GridInfo);
    }
    if (nPage > 12)
        return 0;
    if (!sub_000000014023E300(inventory, item, nPage, 0, 0, 0))
        return 0;
    return 1;
}
