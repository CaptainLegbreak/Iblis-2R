// Returns the instance at 0x143BF8438, creating it first (0x1418A2220) when there is none yet.

void sub_00000001418A2220();   // 0x00000001418A2220
extern void* g_0000000143BF8438;   // 0x0000000143BF8438

// 0x00000001418A21C0
void* sub_00000001418A21C0()
{
    if (!g_0000000143BF8438)
    {
        sub_00000001418A2220();
    }

    return g_0000000143BF8438;
}
