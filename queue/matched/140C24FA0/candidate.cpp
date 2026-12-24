// Ported by tools/clone_port.py from the verified 0x000000014057C380 (sub_000000014057C380): the same code once relocations are masked.
extern unsigned long long g_0000000141C33528;   // 0x0000000141C33528
struct Set_140C24E60;
extern Set_140C24E60 g_0000000141C33518;   // 0x0000000141C33518
extern float g_0000000141C33530;   // 0x0000000141C33530
struct BlzHashTable;
void sub_0000000140C25020(BlzHashTable* pMap, unsigned long long nBuckets);   // 0x0000000140C25020

static inline float GetLoadFactor() { return (float)g_0000000141C33528 / (float)(*(unsigned long long*)&g_0000000141C33518); }
// Rehashes the global map when its load factor is above the maximum.
// 0x0000000140C24FA0
bool sub_0000000140C24FA0()
{
    if (GetLoadFactor() > g_0000000141C33530)
    {
        // the map itself is an argument nothing reads: link-time code generation dropped it
        sub_0000000140C25020(0, (*(unsigned long long*)&g_0000000141C33518) * 2);
        return true;
    }
    return false;
}
