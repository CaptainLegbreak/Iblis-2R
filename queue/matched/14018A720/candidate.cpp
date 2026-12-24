#include "D2Assert.h"
struct Overlay
{
    int type, id, current, nextId;
    char gap10[0xA0];
    Overlay* next;
};
struct Gfx
{
    char prefix[0x440];
    Overlay* overlays;
};
struct Unit
{
    char prefix[0x78];
    Gfx* gfx;
    char tail[0x13D];
    unsigned char tableIndex;
};
struct States
{
    short unknown, overlay[4], cast;
};
struct Record_140067400
{
    char prefix[0xA8];
    int count;
};
States* sub_0000000140180910(unsigned char, int); // 0x0000000140180910
// iblis: differs same canonical44-byte state record pointer, actual overlay prefix fields2/4/6 exposed.
Record_140067400* sub_0000000140067400(unsigned char, int); // 0x0000000140067400
static __declspec(noinline) void sub_00000001400CB260(Unit*, int, int);
inline unsigned char Version(Unit* u)
{
    if (!u)
        return 0;
    return u->tableIndex;
}
inline int OverlayId(short value)
{
    return value >= 0 ? value : -1;
}
inline void Variants(Unit* u, int overlay)
{
    if (overlay == -1)
        return;
    auto row = sub_0000000140067400(Version(u), overlay);
    int count = !(row) ? 0 : row->count;
    for (int i = 0; i < count; ++i)
        sub_00000001400CB260(u, 0, overlay + i);
}
// Full primary PlrSkills.cpp512 StateOverlayPairs, GetOverlay167 and OverlayVariants185. Exact StateSet8 parent ordinal plus full direct3-API callset establishes source role.
// 0x000000014018A720
void sub_000000014018A720(Unit* u, int state)
{
    auto row = sub_0000000140180910(Version(u), state);
    if (!row)
        return;
    const int one = OverlayId(row->overlay[0]), two = OverlayId(row->overlay[1]), three = OverlayId(row->overlay[2]);
    if (one != -1)
    {
        Variants(u, one);
        Variants(u, one + 1);
    }
    if (two != -1)
    {
        Variants(u, two);
        Variants(u, two + 1);
    }
    if (three != -1)
    {
        Variants(u, three);
        Variants(u, three + 1);
    }
}

void sub_00000001400C6EF0(Unit*, Overlay*); // 0x00000001400C6EF0
// iblis: differs complete known primaryGfx1856 RemoveStateOverlay is an opaque two-pointer ordinary API.
// Complete independently matched193B body, all3 original inputs retained; no synthetic clobber/preservation annotation.
// 0x00000001400CB260
static void sub_00000001400CB260(Unit* u, int unused, int id)
{
    if (!u)
        return;
    auto gfx = u->gfx;
    if (!gfx)
        return;
    D2_ASSERT(sub_0000000140067400(u->tableIndex, id));
    auto overlay = gfx->overlays;
    while (overlay)
    {
        auto next = overlay->next;
        if (overlay->id == id)
        {
            sub_00000001400C6EF0(u, overlay);
            return;
        }
        int type = overlay->type;
        if ((type == 4 || type == 9) && (overlay->current == id || overlay->nextId == id))
        {
            sub_00000001400C6EF0(u, overlay);
            return;
        }
        overlay = next;
    }
}
