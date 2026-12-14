extern unsigned long long g_0000000141D274A8;   // 0x0000000141D274A8
extern unsigned long long g_0000000141D27498;   // 0x0000000141D27498
extern float g_0000000141D274B0;   // 0x0000000141D274B0
void sub_000000014130EB70(unsigned long long nBuckets);   // 0x000000014130EB70
// iblis: differs LTCG folded the map's this pointer at this call

// Rehashes the global map when its load factor is above the maximum.
// 0x000000014130EAF0
bool sub_000000014130EAF0()
{
    unsigned long long nBuckets = g_0000000141D27498;
    if ((float)g_0000000141D274A8 / (float)nBuckets > g_0000000141D274B0)
    {
        sub_000000014130EB70(nBuckets * 2);
        return true;
    }
    return false;
}
