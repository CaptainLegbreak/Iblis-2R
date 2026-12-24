#include "D2Assert.h"

struct Range_14025BB80
{
    int start;
    int end;
};
struct Entry_14025BB80
{
    int key;
    int sub;
    unsigned char kind;
    unsigned char minLevel;
    unsigned char maxLevel;
    char pad;
    int values[4];
    int count;
};
extern Range_14025BB80 g_0000000141DEC7F0[];   // 0x0000000141DEC7F0
extern void* g_0000000141D26180;               // 0x0000000141D26180
extern unsigned g_0000000141C81470;            // 0x0000000141C81470
extern unsigned g_0000000141C81474;            // 0x0000000141C81474

inline unsigned Random()
{
    unsigned long long value = 0x6ac690c5ull * g_0000000141C81470 + g_0000000141C81474;
    g_0000000141C81470 = (unsigned)value;
    g_0000000141C81474 = (unsigned)(value >> 32);
    return (unsigned)value;
}
inline unsigned Limited(int maximum)
{
    unsigned r;
    if (maximum <= 0)
        r = 0;
    else if ((maximum - 1) & maximum)
        r = Random() % static_cast<unsigned>(maximum);
    else
        r = Random() & (maximum - 1);
    return r;
}

// 0x000000014025BB80
int sub_000000014025BB80(int key, int sub, int kind, int level)
{
    if (!key)
        return -1;
    int start = g_0000000141DEC7F0[key].start;
    int end = g_0000000141DEC7F0[key].end;
    if (start == -1)
        return -1;
    D2_ASSERT(end != -1);
    for (int i = start; i < end; ++i) {
        Entry_14025BB80* e = &((Entry_14025BB80*)g_0000000141D26180)[i];
        if (e->key != key || e->sub != sub)
            continue;
        if (e->kind != 0xff && e->kind != kind)
            continue;
        if (e->minLevel == 0xff || (e->minLevel <= level && e->maxLevel >= level)) {
            return e->values[Limited(e->count)];
        }
    }
    return -1;
}
