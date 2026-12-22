// Ported by tools/clone_port.py from the verified 0x00000001405EAF20 (sub_00000001405EAF20): the same code once relocations are masked.
extern unsigned long long g_0000000141D0B620;   // 0x0000000141D0B620
extern unsigned long long g_0000000141D0B610;   // 0x0000000141D0B610
extern float g_0000000141D0B628;   // 0x0000000141D0B628
struct BlzHashTable;
void sub_00000001408523E0(BlzHashTable* pMap, unsigned long long nBuckets);   // 0x00000001408523E0

static inline float GetLoadFactor() { return (float)g_0000000141D0B620 / (float)g_0000000141D0B610; }
// Rehashes the global map when its load factor is above the maximum.
// 0x0000000140852360
bool sub_0000000140852360()
{
    if (GetLoadFactor() > g_0000000141D0B628)
    {
        // the map itself is an argument nothing reads: link-time code generation dropped it
        sub_00000001408523E0(0, g_0000000141D0B610 * 2);
        return true;
    }
    return false;
}
