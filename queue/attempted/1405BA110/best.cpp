extern int g_0000000141F6C978;   // 0x0000000141F6C978

// Returns a type id taken from the global counter the first time it is asked for.
// 0x00000001405BA110
int sub_00000001405BA110()
{
    static int s_nId = g_0000000141F6C978++;
    return s_nId;
}
