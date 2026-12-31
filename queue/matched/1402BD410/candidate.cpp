#include <vcruntime_new.h>
using U32 = unsigned;
using U64 = unsigned long long;
struct Point
{
    int x, y;
};
struct Seed
{
    U32 low, high;
};
struct Outdoor
{
    char prefix[0xB0];
    int width, gridHeight;
};
struct Level
{
    char prefix[0x18];
    Outdoor* out;
    char gap20[0x1C4];
    Seed pSeed;
};
bool sub_00000001402ABBF0(unsigned char, Level*, int, int, int, int, int);  // 0x1402ABBF0
// iblis: differs all seven arguments are set at this call and the callee reads them
void sub_00000001402ABD90(unsigned char, Level*, int, int, int, int, bool); // 0x1402ABD90
// iblis: differs all seven arguments are set at this call
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0(); // 0x14075F1C0
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(U64, U64);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*);
};
extern IAllocator_415AEB00 allocator; // 0x0000000141C1BEE0
inline IAllocator_415AEB00* GetAllocator() { return &allocator; }
inline void Free(void* p)
{
    sub_000000014075F1C0();
    if (p)
        GetAllocator()->Free(p);
}
inline U32 Random(Seed* s)
{
    unsigned long long nNew = s->low * 0x6AC690C5ull + s->high;
    s->high = *(unsigned int*)((char*)&nNew + 4);
    s->low = *(unsigned int*)&nNew;
    return s->low;
}
inline int Limited(Seed* s, int maximum)
{
    if (maximum <= 0)
        return 0;
    if ((unsigned int)(maximum - 1) & (unsigned int)maximum)
        return Random(s) % (unsigned int)maximum;
    return Random(s) & (maximum - 1);
}
// Puts presets on the level in a random order of its rooms: any of first to last, up to maximum of them.
// 0x00000001402BD410
void sub_00000001402BD410(unsigned char version, Level* level, int first, int last, int maximum)
{
    const int& nLast = last;
    Outdoor* out = level->out;
    int variants = nLast - first + 1;
    int spawned = 0;
    int width = out->width;
    int count = out->gridHeight * width;
    if (count)
    {
        sub_000000014075F1C0();
        void* memory = GetAllocator()->Allocate(8ull * count, 4);
        Point* coords = ::new (memory) Point[count]();
        for (int i = 0; i < count; ++i)
        {
            coords[i].x = i % width;
            coords[i].y = i / width;
        }
        for (int i = 0; i < count; ++i)
        {
            int a = static_cast<int>(Limited(&level->pSeed, count));
            int b = static_cast<int>(Limited(&level->pSeed, count));
            const Point temporary = coords[a];
            coords[a] = coords[b];
            coords[b] = temporary;
        }
        for (int i = 0; i < count; ++i)
        {
            int x = coords[i].x, y = coords[i].y;
            int preset = first + Limited(&level->pSeed, variants);
            if (sub_00000001402ABBF0(version, level, x, y, preset, 0, 15))
            {
                sub_00000001402ABD90(version, level, x, y, preset, -1, false);
                ++spawned;
                if (maximum > 0 && spawned >= maximum)
                {
                    Free(coords);
                    return;
                }
            }
        }
        Free(coords);
    }
}
