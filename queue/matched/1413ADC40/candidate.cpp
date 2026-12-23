extern unsigned long long g_0000000141D27500;   // 0x0000000141D27500
struct BlzHashTable;
extern BlzHashTable g_141D274F0;   // 0x0000000141D274F0
extern float g_0000000141D27508;   // 0x0000000141D27508
struct BlzHashTable;
void sub_1413ADCC0(BlzHashTable* pMap, unsigned long long nBuckets);   // 0x00000001413ADCC0

static inline float GetLoadFactor() { return (float)g_0000000141D27500 / (float)*(unsigned long long*)&g_141D274F0; }
// Rehashes the global map when its load factor is above the maximum.
// 0x00000001413ADC40
bool sub_00000001413ADC40()
{
    if (GetLoadFactor() > g_0000000141D27508)
    {
        // the map itself is an argument nothing reads: link-time code generation dropped it
        sub_1413ADCC0(0, *(unsigned long long*)&g_141D274F0 * 2);
        return true;
    }
    return false;
}
