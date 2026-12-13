// A type id: the first call takes the next number from the shared counter.
extern int g_0000000141F6C978;   // 0x0000000141F6C978

// 0x000000014053D560
int sub_000000014053D560()
{
    static int s_nId = g_0000000141F6C978++;
    return s_nId;
}
