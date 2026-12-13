// 0x000000014053D3E0-family type id
extern int g_0000000141F6C978;   // 0x0000000141F6C978

// 0x000000014053D500
int sub_000000014053D500()
{
    static int s_nId = g_0000000141F6C978++;
    return s_nId;
}
