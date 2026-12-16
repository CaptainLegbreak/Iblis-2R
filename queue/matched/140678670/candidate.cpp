struct Hit { int index, count; };
struct HitRegion { int x, y, width, height; };
struct HitList
{
    unsigned char pad[0x7A0];
    HitRegion* entries;
    unsigned long long count;
};

// 0x0000000140678670
HitRegion* sub_0000000140678670(HitList* list, HitRegion* result, Hit hit)
{
    if (hit.index >= 0 && hit.index < list->count)
    {
        *result = list->entries[hit.index];
        return result;
    }
    result->x = 0;
    result->y = 0;
    result->width = 0;
    result->height = 0;
    return result;
}
