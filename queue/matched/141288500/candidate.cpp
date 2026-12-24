// Ported by tools/clone_port.py from the verified 0x000000014057C380 (sub_000000014057C380): the same code once relocations are masked.
extern unsigned long long g_0000000141C38288;   // 0x0000000141C38288
extern unsigned long long g_0000000141C38278;   // 0x0000000141C38278
extern float g_0000000141C38290;   // 0x0000000141C38290
struct BlzHashTable;
void sub_0000000141288580(BlzHashTable* pMap, unsigned long long nBuckets);   // 0x0000000141288580

static inline float GetLoadFactor() { return (float)g_0000000141C38288 / (float)g_0000000141C38278; }
// Rehashes the global map when its load factor is above the maximum.
// 0x0000000141288500
bool sub_0000000141288500()
{
    if (GetLoadFactor() > g_0000000141C38290)
    {
        // the map itself is an argument nothing reads: link-time code generation dropped it
        sub_0000000141288580(0, g_0000000141C38278 * 2);
        return true;
    }
    return false;
}
