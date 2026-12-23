extern unsigned long long g_0000000141A88750;   // 0x0000000141A88750
extern char g_0000000141A88740[];   // 0x0000000141A88740
// iblis: differs the global hash map object starts here; this unit only reads its first word (the bucket count) and passes its address
extern float g_0000000141A88758;   // 0x0000000141A88758
struct BlzIntHashTable;
void sub_0000000140661C50(BlzIntHashTable* pMap, unsigned long long nBuckets);   // 0x0000000140661C50


// Rehashes the global map when its load factor is above the maximum.
// 0x0000000140661B60
bool sub_0000000140661B60()
{
    unsigned long long nBuckets = (*(unsigned long long*)g_0000000141A88740);
    if ((float)g_0000000141A88750 / (float)nBuckets > g_0000000141A88758)
    {
        // the map itself is an argument nothing reads: link-time code generation dropped it
        sub_0000000140661C50(0, nBuckets * 2);
        return true;
    }
    return false;
}
