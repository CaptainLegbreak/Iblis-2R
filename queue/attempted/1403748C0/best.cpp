void sub_0000000140374940(unsigned long long nCount, unsigned long long nBuckets);   // 0x0000000140374940
extern unsigned long long g_0000000141F95A40;   // 0x0000000141F95A40
extern unsigned long long g_0000000141F95A50;   // 0x0000000141F95A50
extern float g_0000000141F95A58;   // 0x0000000141F95A58
// 0x00000001403748C0
bool sub_00000001403748C0()
{
    unsigned long long nBuckets = g_0000000141F95A40;
    if ((float)g_0000000141F95A50 / (float)nBuckets > g_0000000141F95A58)
    {
        sub_0000000140374940(g_0000000141F95A50, nBuckets * 2);
        return true;
    }
    return false;
}
