// Ported by tools/clone_port.py from the verified 0x00000001405EAF20 (sub_00000001405EAF20): the same code once relocations are masked.
extern unsigned long long g_0000000141F95A50;   // 0x0000000141F95A50
extern char g_0000000141F95A40[];   // 0x0000000141F95A40
// iblis: differs the global hash map object starts here; this unit only reads its first word (the bucket count) and passes its address
extern float g_0000000141F95A58;   // 0x0000000141F95A58
struct BlzIntHashTable;
void sub_0000000140374940(BlzIntHashTable* pMap, unsigned long long nBuckets);   // 0x0000000140374940

static inline float GetLoadFactor() { return (float)g_0000000141F95A50 / (float)(*(unsigned long long*)g_0000000141F95A40); }
// Rehashes the global map when its load factor is above the maximum.
// 0x00000001403748C0
bool sub_00000001403748C0()
{
    if (GetLoadFactor() > g_0000000141F95A58)
    {
        // the map itself is an argument nothing reads: link-time code generation dropped it
        sub_0000000140374940(0, (*(unsigned long long*)g_0000000141F95A40) * 2);
        return true;
    }
    return false;
}
