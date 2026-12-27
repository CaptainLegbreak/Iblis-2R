typedef unsigned long long U64;

struct Cache
{
    char a[0x18];
    int style;                              // 0x18
    int sequence;                           // 0x1C
};
struct Tile
{
    int screenX, screenY;                   // 0x00
    int x, y;                               // 0x08
    char a10[8];
    unsigned flags;                         // 0x18
    char a1c[4];
    Cache* cache;                           // 0x20
    int type;                               // 0x28
    char a2c[4];
    Tile* next;                             // 0x30
    int popFlags;                           // 0x38
    unsigned char red, green, blue, intensity;   // 0x3C
    int popTick;                            // 0x40
};
struct Grid
{
    char a[0x14];
    int floors;                             // 0x14
    int roofs;                              // 0x18
    char a1c[0x24];
    Tile* floorData;                        // 0x40
};
struct Drlg;
struct Level
{
    int type;                               // 0x00
    unsigned flags;                         // 0x04
    char a8[0x1C0];
    Drlg* drlg;                             // 0x1C8
    char a1d0[0x28];
    int id;                                 // 0x1F8
};
struct Entry_1402B26D0
{
    char a[0x2C];
    int nId;                                // 0x2C
    char a30[0x20];
    int lit;                                // 0x50
    char a54[8];
    unsigned char mode;                     // 0x5C
};
struct Record_1402B26D0
{
    void* unused;                           // 0x00
    Record_1402B26D0* next;                 // 0x08
    int enabled;                            // 0x10
    Tile* unselected;                       // 0x18
    Entry_1402B26D0* pEntry;                // 0x20
    Tile* selected;                         // 0x28
};
struct Coord
{
    int x, y;
};
struct Rect
{
    int x, y, width, height;
};
struct Room
{
    char a[0x50];
    unsigned flags;                         // 0x50
    char a54[4];
    void* active;                           // 0x58
    Rect coord;                             // 0x60
    char a70[8];
    Record_1402B26D0* warps;                // 0x78
    char a80[8];
    Grid* grid;                             // 0x88
    Level* level;                           // 0x90
};
struct Data_14029E430
{
    int n0;
};
struct Owner_14029E430;
Data_14029E430* WarpInfo(unsigned char, Owner_14029E430*, int);   // 0x000000014029E430
// iblis: differs the first parameter is the data set's byte
Cache* sub_00000001402B1EA0(Room*, int, U64);   // 0x00000001402B1EA0
void sub_00000001402B26D0(unsigned char, Record_1402B26D0*, int);   // 0x00000001402B26D0
int sub_00000001402B2550(unsigned char, Room*, Tile*, int, int, U64, Cache*);   // 0x00000001402B2550
// iblis: differs the packed tile flags are passed by value, not as a pointer
extern const Coord g_0000000141644510[4] = { { 0, 0 }, { 1, 0 }, { 0, 1 }, { 1, 1 } };   // 0x0000000141644510

__forceinline int Destination(unsigned char v, Level* l, unsigned char index)
{
    return reinterpret_cast<int*>(WarpInfo(v, reinterpret_cast<Owner_14029E430*>(l->drlg), l->id))[index];
}
// Adds a floor tile to the room's grid and to a list.
__forceinline Tile* Floor(unsigned char v, Room* r, Tile** out, int x, int y, U64 packed, Cache* cache)
{
    auto grid = r->grid;
    Tile* tile = &grid->floorData[grid->floors];
    if (out)
    {
        tile->next = *out;
        *out = tile;
    }
    else
        tile->next = nullptr;
    ++grid->floors;
    sub_00000001402B2550(v, r, tile, x, y, packed, cache);
    return tile;
}
inline int Style(Cache* c) { return c->style; }
inline int Sequence(Cache* c) { return c->sequence; }

// Finds the room's warp that leads where the packed tile says, sets it up and, when it lights up, adds its four
// selected tiles and collects the unselected ones it replaces.
// 0x00000001402B29E0
void sub_00000001402B29E0(unsigned char v, Room* r, int x, int y, U64 packed, int type)
{
    --x;
    r->flags |= 0x800000;
    Record_1402B26D0* w = r->warps;
    int destination = Destination(v, r->level, (packed >> 20) & 0x3F);
    while (w && w->pEntry->nId != destination)
        w = w->next;
    if (w)
    {
        sub_00000001402B26D0(v, w, type);
        if (w->pEntry->lit)
        {
            const unsigned char sequence = static_cast<unsigned char>(packed >> 8);
            for (int i = 0; i < 4; ++i)
            {
                unsigned next = ((static_cast<unsigned>(sequence) << 12) | static_cast<unsigned>(i) | 4u) << 8;
                const Coord* const offset = &g_0000000141644510[i];
                Cache* c = sub_00000001402B1EA0(r, 0, next);
                Tile* t = Floor(v, r, &w->selected, offset->x + x, y - 1 + offset->y, next, c);
                t->flags |= 8;
            }
            Tile* t = r->grid->floorData;
            for (int i = 0; i < r->grid->floors; ++i)
            {
                if (Style(t->cache) == sequence && static_cast<unsigned>(Sequence(t->cache)) < 4)
                {
                    t->next = w->unselected;
                    w->unselected = t;
                }
                ++t;
            }
        }
    }
}
