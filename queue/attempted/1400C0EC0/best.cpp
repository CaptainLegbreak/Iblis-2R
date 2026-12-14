struct Unit;
struct Grid;
struct GridInfo;
struct Inventory {
    unsigned int signature;
    unsigned char reserved[60];
    Unit* cursor;
};

extern GridInfo g_GridInfo; // 0x141995918
Grid* sub_0000000140285100(Inventory*, int, GridInfo*); // 0x140285100
int sub_00000001402852F0(Inventory* inventory, Unit* item, unsigned int nPage, int nX, int nY, int nFlags); // 0x1402852F0

// 0x00000001400C0EC0
int sub_00000001400C0EC0(Inventory* inventory, Unit* item, unsigned int nPage)
{
    if (!item || !inventory)
        return 0;
    if (inventory->signature == 0x1020304)
    {
        if (nPage > 12)
            return 0;
        sub_0000000140285100(inventory, 0, &g_GridInfo);
    }
    if (nPage > 12)
        return 0;
    if (!sub_00000001402852F0(inventory, item, nPage, 0, 0, 0))
        return 0;
    return 1;
}
