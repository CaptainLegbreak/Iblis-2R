extern unsigned long long g_000000014195A418;   // 0x000000014195A418
extern unsigned long long g_000000014195A408;   // 0x000000014195A408
extern float g_000000014195A420;   // 0x000000014195A420
struct BlzHashTable;
void sub_000000014057C400(BlzHashTable* pMap, unsigned long long nBuckets);   // 0x000000014057C400

static inline float GetLoadFactor() { return (float)g_000000014195A418 / (float)g_000000014195A408; }
// Rehashes the global map when its load factor is above the maximum.
// 0x000000014057C380
bool sub_000000014057C380()
{
    if (GetLoadFactor() > g_000000014195A420)
    {
        // the map itself is an argument nothing reads: link-time code generation dropped it
        sub_000000014057C400(0, g_000000014195A408 * 2);
        return true;
    }
    return false;
}
