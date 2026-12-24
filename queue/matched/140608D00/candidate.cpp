struct Point { int x, y; };
// Coordinates are followed by extents, which are added to the origin for the upper bounds.
struct HitRegion { int x, y, width, height; };
struct Hit { int index, count; };
struct HitList {
    unsigned char pad[1952];
    HitRegion* entries;
    unsigned long long count;
};
struct UI {
    char pad0[0xB9];
    bool bEnabled;
};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
extern float g_0000000141DEF328; // 0x0000000141DEF328

// 0x0000000140608D00
Hit* sub_0000000140608D00(HitList* list, Hit* result, Point point)
{
    bool active = g_0000000141E076A8 ? g_0000000141E076A8->bEnabled : g_0000000141DEF328 > 0.0f;
    if (active) {
        for (int i = 0; i < list->count; ++i) {
            HitRegion& r = list->entries[i];
            if (point.x >= r.x && point.y >= r.y && point.x < r.x + r.width && point.y < r.y + r.height) {
                result->index = i;
                result->count = 1;
                return result;
            }
        }
    }
    result->index = -1;
    result->count = -1;
    return result;
}
