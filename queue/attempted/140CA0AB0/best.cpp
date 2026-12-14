extern unsigned long long g_0000000141D226F8;   // 0x0000000141D226F8
extern unsigned long long g_0000000141D226E8;   // 0x0000000141D226E8
extern float g_0000000141D22700;   // 0x0000000141D22700
void sub_0000000140CA0B30(unsigned long long nBuckets);   // 0x0000000140CA0B30
// iblis: differs LTCG folded the map's this pointer at this call

// Rehashes the global map when its load factor is above the maximum.
// 0x0000000140CA0AB0
bool sub_0000000140CA0AB0()
{
    unsigned long long nBuckets = g_0000000141D226E8;
    if ((float)g_0000000141D226F8 / (float)nBuckets > g_0000000141D22700)
    {
        sub_0000000140CA0B30(nBuckets * 2);
        return true;
    }
    return false;
}
