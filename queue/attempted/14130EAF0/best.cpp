extern unsigned long long g_0000000141D274A8;   // 0x0000000141D274A8
extern unsigned long long g_0000000141D27498;   // 0x0000000141D27498
extern float g_0000000141D274B0;   // 0x0000000141D274B0
struct Map_14130EAF0;
void sub_000000014130EB70(Map_14130EAF0* pMap, unsigned long long nBuckets);   // 0x000000014130EB70

static inline float GetLoadFactor() { return (float)g_0000000141D274A8 / (float)g_0000000141D27498; }
// Rehashes the global map when its load factor is above the maximum.
// 0x000000014130EAF0
bool sub_000000014130EAF0()
{
    if (GetLoadFactor() > g_0000000141D274B0)
    {
        // the map itself is an argument nothing reads: link-time code generation dropped it
        sub_000000014130EB70(0, g_0000000141D27498 * 2);
        return true;
    }
    return false;
}
