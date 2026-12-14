extern unsigned long long g_0000000141A888B0;   // 0x0000000141A888B0
extern unsigned long long g_0000000141A888A0;   // 0x0000000141A888A0
extern float g_0000000141A888B8;   // 0x0000000141A888B8
void sub_000000014067B0A0(unsigned long long nBuckets);   // 0x000000014067B0A0
// iblis: differs LTCG folded the map's this pointer at this call

// Rehashes the global map when its load factor is above the maximum.
// 0x000000014067AE00
bool sub_000000014067AE00()
{
    unsigned long long nBuckets = g_0000000141A888A0;
    if ((float)g_0000000141A888B0 / (float)nBuckets > g_0000000141A888B8)
    {
        sub_000000014067B0A0(nBuckets * 2);
        return true;
    }
    return false;
}
