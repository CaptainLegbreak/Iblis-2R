// A type id: the first call takes the next number from the shared counter.
extern int g_0000000141F6C978;   // 0x0000000141F6C978

// 0x00000001405D0BC0
int sub_00000001405D0BC0()
{
    static int s_nId = g_0000000141F6C978++;
    return s_nId;
}
