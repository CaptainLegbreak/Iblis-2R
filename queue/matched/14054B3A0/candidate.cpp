// A type id: the first call takes the next number from the shared counter.
extern int g_0000000141E7D6F4;   // 0x0000000141E7D6F4

// 0x000000014054B3A0
int sub_000000014054B3A0()
{
    static int s_nId = g_0000000141E7D6F4++;
    return s_nId;
}
