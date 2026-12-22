extern unsigned long long g_0000000141F95A50;   // 0x0000000141F95A50
extern unsigned long long g_0000000141F95A40;   // 0x0000000141F95A40
extern float g_0000000141F95A58;   // 0x0000000141F95A58
struct Map_1403748C0;
void sub_0000000140374940(Map_1403748C0* pMap, unsigned long long nBuckets);   // 0x0000000140374940

static inline float GetLoadFactor() { return (float)g_0000000141F95A50 / (float)g_0000000141F95A40; }
// Rehashes the global map when its load factor is above the maximum.
// 0x00000001403748C0
bool sub_00000001403748C0()
{
    if (GetLoadFactor() > g_0000000141F95A58)
    {
        // the map itself is an argument nothing reads: link-time code generation dropped it
        sub_0000000140374940(0, g_0000000141F95A40 * 2);
        return true;
    }
    return false;
}
