// Ported by tools/clone_port.py from the verified 0x00000001405EAF20 (sub_00000001405EAF20): the same code once relocations are masked.
extern unsigned long long g_0000000141D226F8;   // 0x0000000141D226F8
struct Set_140CA0970;
extern Set_140CA0970 g_0000000141D226E8;   // 0x0000000141D226E8
// iblis: differs the global hash map object starts here; this unit only reads its first word (the bucket count) and passes its address
extern float g_0000000141D22700;   // 0x0000000141D22700
struct BlzHashTable;
void sub_0000000140CA0B30(BlzHashTable* pMap, unsigned long long nBuckets);   // 0x0000000140CA0B30

static inline float GetLoadFactor() { return (float)g_0000000141D226F8 / (float)(*(unsigned long long*)&g_0000000141D226E8); }
// Rehashes the global map when its load factor is above the maximum.
// 0x0000000140CA0AB0
bool sub_0000000140CA0AB0()
{
    if (GetLoadFactor() > g_0000000141D22700)
    {
        // the map itself is an argument nothing reads: link-time code generation dropped it
        sub_0000000140CA0B30(0, (*(unsigned long long*)&g_0000000141D226E8) * 2);
        return true;
    }
    return false;
}
