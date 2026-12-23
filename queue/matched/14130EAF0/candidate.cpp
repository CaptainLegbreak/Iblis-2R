// Ported by tools/clone_port.py from the verified 0x00000001405EAF20 (sub_00000001405EAF20): the same code once relocations are masked.
extern unsigned long long g_0000000141D274A8;   // 0x0000000141D274A8
extern char g_0000000141D27498[];   // 0x0000000141D27498
// iblis: differs the global hash map object starts here; this unit only reads its first word (the bucket count) and passes its address
extern float g_0000000141D274B0;   // 0x0000000141D274B0
struct BlzHashTable;
void sub_000000014130EB70(BlzHashTable* pMap, unsigned long long nBuckets);   // 0x000000014130EB70

static inline float GetLoadFactor() { return (float)g_0000000141D274A8 / (float)(*(unsigned long long*)g_0000000141D27498); }
// Rehashes the global map when its load factor is above the maximum.
// 0x000000014130EAF0
bool sub_000000014130EAF0()
{
    if (GetLoadFactor() > g_0000000141D274B0)
    {
        // the map itself is an argument nothing reads: link-time code generation dropped it
        sub_000000014130EB70(0, (*(unsigned long long*)g_0000000141D27498) * 2);
        return true;
    }
    return false;
}
