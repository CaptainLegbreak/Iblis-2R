extern int g_0000000141F6C978;   // 0x0000000141F6C978

// Returns this type's id, taken from the shared counter the first time it is asked for.
// 0x00000001405B9930
int sub_00000001405B9930()
{
    static int s_nId = g_0000000141F6C978++;
    return s_nId;
}
