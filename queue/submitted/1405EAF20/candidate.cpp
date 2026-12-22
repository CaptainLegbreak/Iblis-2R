extern unsigned long long g_0000000141A49618;   // 0x0000000141A49618
extern unsigned long long g_0000000141A49608;   // 0x0000000141A49608
extern float g_0000000141A49620;   // 0x0000000141A49620
struct BlzHashTable;
void sub_00000001405EAFA0(BlzHashTable* pMap, unsigned long long nBuckets);   // 0x00000001405EAFA0

static inline float GetLoadFactor() { return (float)g_0000000141A49618 / (float)g_0000000141A49608; }
// Rehashes the global map when its load factor is above the maximum.
// 0x00000001405EAF20
bool sub_00000001405EAF20()
{
    if (GetLoadFactor() > g_0000000141A49620)
    {
        // the map itself is an argument nothing reads: link-time code generation dropped it
        sub_00000001405EAFA0(0, g_0000000141A49608 * 2);
        return true;
    }
    return false;
}
