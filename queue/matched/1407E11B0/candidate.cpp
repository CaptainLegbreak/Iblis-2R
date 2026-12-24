// Ported by tools/clone_port.py from the verified 0x000000014057C380 (sub_000000014057C380): the same code once relocations are masked.
extern unsigned long long g_0000000141C1C450;   // 0x0000000141C1C450
extern unsigned long long g_0000000141C1C440;   // 0x0000000141C1C440
extern float g_0000000141C1C458;   // 0x0000000141C1C458
struct BlzHashTable;
void sub_00000001407E1230(BlzHashTable* pMap, unsigned long long nBuckets);   // 0x00000001407E1230

static inline float GetLoadFactor() { return (float)g_0000000141C1C450 / (float)g_0000000141C1C440; }
// Rehashes the global map when its load factor is above the maximum.
// 0x00000001407E11B0
bool sub_00000001407E11B0()
{
    if (GetLoadFactor() > g_0000000141C1C458)
    {
        // the map itself is an argument nothing reads: link-time code generation dropped it
        sub_00000001407E1230(0, g_0000000141C1C440 * 2);
        return true;
    }
    return false;
}
