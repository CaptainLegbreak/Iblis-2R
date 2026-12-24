extern unsigned long long g_0000000141C382E0;   // 0x0000000141C382E0
struct BlzHashTable;
extern BlzHashTable g_141C382D0;   // 0x0000000141C382D0
extern float g_0000000141C382E8;   // 0x0000000141C382E8
struct BlzHashTable;
void sub_14131E680(BlzHashTable* pMap, unsigned long long nBuckets);   // 0x000000014131E680

static inline float GetLoadFactor() { return (float)g_0000000141C382E0 / (float)*(unsigned long long*)&g_141C382D0; }
// Rehashes the global map when its load factor is above the maximum.
// 0x000000014131E600
bool sub_000000014131E600()
{
    if (GetLoadFactor() > g_0000000141C382E8)
    {
        // the map itself is an argument nothing reads: link-time code generation dropped it
        sub_14131E680(0, *(unsigned long long*)&g_141C382D0 * 2);
        return true;
    }
    return false;
}
