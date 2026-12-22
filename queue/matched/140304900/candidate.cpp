using U64 = unsigned long long;
using S64 = long long;
struct Grid
{
    char prefix[8];
    int width, height, count;
    U64* slots;
    int* rows;
};
struct Outdoor
{
    unsigned flags;
    Grid grids[4];
    int width, rooms, gridWidth, gridHeight;
};
struct Level
{
    char prefix[0x18];
    Outdoor* out;
};
struct Pair_140304900
{
    int left, right;
};
extern const Pair_140304900 g_0000000141731350[12] = {{2, 2}, {0, 3}, {1, 1}, {3, 0}, {0, 2}, {0, 1}, {1, 0}, {2, 0}, {2, 3}, {1, 3}, {3, 1}, {3, 2}};   // 0x141731350
void sub_00000001402F3BA0(unsigned char, Level*, int, int, int, int, bool);   // 0x1402F3BA0
// iblis: differs completeprimarySpawnEx and currentseven-slot API proof; allinputs retained.
void sub_0000000140304700(unsigned char, Level*, int);   // 0x140304700
inline U64 Cell(Grid* g, S64 x, S64 y)
{
    return g->slots[S64(g->rows[y]) + x];
}
inline int Kind(Grid* g, S64 x, S64 y)
{
    return static_cast<int>(g->slots[S64(g->rows[y]) + x]);
}
// Full primary OutDesr448; current real Grid slots carry64-bit flags, kind is the source signed lowDWORD.
inline int PairValue(int first, int index, U64 flags)
{
    if (index)
    {
        if (index == 7 && (flags & 0xF0000) == 0x30000)
            return index - 4;
        if (first)
            return g_0000000141731350[index - 4].left;
        return g_0000000141731350[index - 4].right;
    }
    return (flags & 0x100) ? 0 : 3;
}
// Full primary OutDesr512; exactRiver590 parent proves dataset,Level,column three inputs.
// 0x140304900
void sub_0000000140304900(unsigned char version, Level* level, int column)
{
    Outdoor* out = level->out;
    for (int row = 0; row < out->gridHeight; ++row)
    {
        U64 flags = Cell(&out->grids[2], column, row);
        int kind = Kind(&out->grids[0], column, row);
        sub_00000001402F3BA0(version, level, column, row, 26, PairValue(1, kind, flags), false);
        flags = Cell(&out->grids[2], column + 1, row);
        kind = Kind(&out->grids[0], 1 + column, row);
        auto tValue = column + 1;
        sub_00000001402F3BA0(version, level, tValue, row, 27, PairValue(0, kind, flags), false);
    }
    if (out->flags & 0x14)
        sub_0000000140304700(version, level, column);
}
