extern unsigned long long g_0000000141D0B620;   // 0x0000000141D0B620
extern unsigned long long g_0000000141D0B610;   // 0x0000000141D0B610
extern float g_0000000141D0B628;   // 0x0000000141D0B628
void sub_00000001408523E0(unsigned long long nBuckets);   // 0x00000001408523E0
// iblis: differs LTCG folded the map's this pointer at this call

// Rehashes the global map when its load factor is above the maximum.
// 0x0000000140852360
bool sub_0000000140852360()
{
    unsigned long long nBuckets = g_0000000141D0B610;
    if ((float)g_0000000141D0B620 / (float)nBuckets > g_0000000141D0B628)
    {
        sub_00000001408523E0(nBuckets * 2);
        return true;
    }
    return false;
}
