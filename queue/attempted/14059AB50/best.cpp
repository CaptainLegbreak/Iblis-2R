extern int g_0000000141F6C978;   // 0x0000000141F6C978

// Returns a type id taken from the global counter the first time it is asked for.
// 0x000000014059AB50
int sub_000000014059AB50()
{
    static int s_nId = g_0000000141F6C978++;
    return s_nId;
}
