extern unsigned long long g_0000000141D226F8;   // 0x0000000141D226F8
extern unsigned long long g_0000000141D226E8;   // 0x0000000141D226E8
extern float g_0000000141D22700;   // 0x0000000141D22700
struct Map_140CA0AB0;
void sub_0000000140CA0B30(Map_140CA0AB0* pMap, unsigned long long nBuckets);   // 0x0000000140CA0B30

static inline float GetLoadFactor() { return (float)g_0000000141D226F8 / (float)g_0000000141D226E8; }
// Rehashes the global map when its load factor is above the maximum.
// 0x0000000140CA0AB0
bool sub_0000000140CA0AB0()
{
    if (GetLoadFactor() > g_0000000141D22700)
    {
        // the map itself is an argument nothing reads: link-time code generation dropped it
        sub_0000000140CA0B30(0, g_0000000141D226E8 * 2);
        return true;
    }
    return false;
}
