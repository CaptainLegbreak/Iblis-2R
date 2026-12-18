// Returns the instance at 0x143BF8440, creating it first (0x1418A2220) when there is none yet.

void sub_00000001418A2220();   // 0x00000001418A2220
extern void* g_0000000143BF8440;   // 0x0000000143BF8440

// 0x00000001418A21F0
void* sub_00000001418A21F0()
{
    if (!g_0000000143BF8440)
    {
        sub_00000001418A2220();
    }

    return g_0000000143BF8440;
}
