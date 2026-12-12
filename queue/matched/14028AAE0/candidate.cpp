struct Unit {
    int type;
    int classId;
    unsigned char reserved[437];
    unsigned char tableIndex;
};
struct D2ItemsTxt {
    unsigned char reserved[286];
    unsigned char width;
    unsigned char height;
};
struct ItemPath {
    unsigned char reserved[8];
    unsigned short x;
    unsigned short y;
};
D2ItemsTxt* sub_000000014025BCE0(unsigned char, int); // 0x14025BCE0

// 0x14028AAE0
void sub_000000014028AAE0(Unit* item, ItemPath* pos, unsigned char grid[][16])
{
    unsigned char width = 0, height = 0;
    if (item && item->type == 4) {
        D2ItemsTxt* record = sub_000000014025BCE0(item->tableIndex, item->classId);
        if (record) {
            width = record->width;
            height = record->height;
        }
    }
    for (unsigned int x = 0; x < width; ++x)
        for (unsigned int y = 0; y < height; ++y)
            grid[pos->x + x][pos->y + y] = 1;
}
