extern unsigned long long g_0000000141A888B0;   // 0x0000000141A888B0
extern char g_0000000141A888A0[];   // 0x0000000141A888A0
// iblis: differs the global hash map object starts here; this unit only reads its first word (the bucket count) and passes its address
extern float g_0000000141A888B8;   // 0x0000000141A888B8
struct BlzIntHashTable;
void sub_000000014067B0A0(BlzIntHashTable* pMap, unsigned long long nBuckets);   // 0x000000014067B0A0


// Rehashes the global map when its load factor is above the maximum.
// 0x000000014067AE00
bool sub_000000014067AE00()
{
    unsigned long long nBuckets = (*(unsigned long long*)g_0000000141A888A0);
    if ((float)g_0000000141A888B0 / (float)nBuckets > g_0000000141A888B8)
    {
        // the map itself is an argument nothing reads: link-time code generation dropped it
        sub_000000014067B0A0(0, nBuckets * 2);
        return true;
    }
    return false;
}
