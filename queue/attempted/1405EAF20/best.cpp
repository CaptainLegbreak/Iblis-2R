extern unsigned long long g_0000000141A49618;   // 0x0000000141A49618
extern unsigned long long g_0000000141A49608;   // 0x0000000141A49608
extern float g_0000000141A49620;   // 0x0000000141A49620
void sub_00000001405EAFA0(unsigned long long nBuckets);   // 0x00000001405EAFA0
// iblis: differs LTCG folded the map's this pointer at this call

// Rehashes the global map when its load factor is above the maximum.
// 0x00000001405EAF20
bool sub_00000001405EAF20()
{
    unsigned long long nBuckets = g_0000000141A49608;
    if ((float)g_0000000141A49618 / (float)nBuckets > g_0000000141A49620)
    {
        sub_00000001405EAFA0(nBuckets * 2);
        return true;
    }
    return false;
}
