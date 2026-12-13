extern int g_0000000141F6C978;   // 0x0000000141F6C978

// Returns a type id taken from the global counter the first time it is asked for.
// 0x00000001406380D0
int sub_00000001406380D0()
{
    static int s_nId = g_0000000141F6C978++;
    return s_nId;
}
