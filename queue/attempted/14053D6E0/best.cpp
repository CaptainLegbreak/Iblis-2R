extern int g_0000000141F6C978;   // 0x0000000141F6C978

// Gives this type's id, taken from the shared counter on first use.
// 0x000000014053D6E0
int sub_000000014053D6E0()
{
    static int s_nId = g_0000000141F6C978++;
    return s_nId;
}
