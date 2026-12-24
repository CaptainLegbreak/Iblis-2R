// Ported by tools/clone_port.py from the verified 0x000000014057C380 (sub_000000014057C380): the same code once relocations are masked.
extern unsigned long long g_0000000141EA6640;   // 0x0000000141EA6640
extern unsigned long long g_0000000141EA6630;   // 0x0000000141EA6630
extern float g_0000000141EA6648;   // 0x0000000141EA6648
struct BlzIntHashTable;
void sub_00000001403294F0(BlzIntHashTable* pMap, unsigned long long nBuckets);   // 0x00000001403294F0

static inline float GetLoadFactor() { return (float)g_0000000141EA6640 / (float)g_0000000141EA6630; }
// Rehashes the global map when its load factor is above the maximum.
// 0x0000000140329470
bool sub_0000000140329470()
{
    if (GetLoadFactor() > g_0000000141EA6648)
    {
        // the map itself is an argument nothing reads: link-time code generation dropped it
        sub_00000001403294F0(0, g_0000000141EA6630 * 2);
        return true;
    }
    return false;
}
