// Returns the instance at 0x143BF8450, creating it first (0x1418A2220) when there is none yet.

void sub_00000001418A2220();   // 0x00000001418A2220
extern void* g_0000000143BF8450;   // 0x0000000143BF8450

// 0x00000001418A2190
void* sub_00000001418A2190()
{
    if (!g_0000000143BF8450)
    {
        sub_00000001418A2220();
    }

    return g_0000000143BF8450;
}
