#include "D2Assert.h"

struct Range_1402A38D0
{
    int start;
    int end;
};
struct Entry_1402A38D0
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
extern Range_1402A38D0 g_0000000141EDBA50[];   // 0x0000000141EDBA50
extern void* g_0000000141E15400;               // 0x0000000141E15400
extern unsigned g_0000000141D70678;            // 0x0000000141D70678
extern unsigned g_0000000141D7067C;            // 0x0000000141D7067C

inline unsigned Random()
{
    unsigned long long value = 0x6ac690c5ull * g_0000000141D70678 + g_0000000141D7067C;
    g_0000000141D70678 = (unsigned)value;
    g_0000000141D7067C = (unsigned)(value >> 32);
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

// 0x00000001402A38D0
int sub_00000001402A38D0(int key, int sub, int kind, int level)
{
    if (!key)
        return -1;
    int start = g_0000000141EDBA50[key].start;
    int end = g_0000000141EDBA50[key].end;
    if (start == -1)
        return -1;
    D2_ASSERT(end != -1);
    for (int i = start; i < end; ++i) {
        Entry_1402A38D0* e = &((Entry_1402A38D0*)g_0000000141E15400)[i];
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
