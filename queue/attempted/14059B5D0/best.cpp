extern int g_0000000141F6C978;   // 0x0000000141F6C978

// Returns this type's id, taken from the shared counter the first time it is asked for.
// 0x000000014059B5D0
int sub_000000014059B5D0()
{
    static int s_nId = g_0000000141F6C978++;
    return s_nId;
}
