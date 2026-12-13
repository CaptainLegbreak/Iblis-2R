extern int g_0000000141F6C978;   // 0x0000000141F6C978

// Gives this type's id, taken from the shared counter on first use.
// 0x0000000140541440
int sub_0000000140541440()
{
    static int s_nId = g_0000000141F6C978++;
    return s_nId;
}
