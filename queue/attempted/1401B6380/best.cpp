extern int g_0000000141F6C978;   // 0x0000000141F6C978

// Gives this type's id, taken from the shared counter on first use.
// 0x00000001401B6380
int sub_00000001401B6380()
{
    static int s_nId = g_0000000141F6C978++;
    return s_nId;
}
