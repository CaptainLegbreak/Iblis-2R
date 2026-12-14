extern unsigned long long g_0000000141A88750;   // 0x0000000141A88750
extern unsigned long long g_0000000141A88740;   // 0x0000000141A88740
extern float g_0000000141A88758;   // 0x0000000141A88758
void sub_0000000140661C50(unsigned long long nBuckets);   // 0x0000000140661C50
// iblis: differs LTCG folded the map's this pointer at this call

// Rehashes the global map when its load factor is above the maximum.
// 0x0000000140661B60
bool sub_0000000140661B60()
{
    unsigned long long nBuckets = g_0000000141A88740;
    if ((float)g_0000000141A88750 / (float)nBuckets > g_0000000141A88758)
    {
        sub_0000000140661C50(nBuckets * 2);
        return true;
    }
    return false;
}
