// Returns the instance at 0x143BF71B8, creating it first (0x1418493D0) when there is none yet.

void sub_00000001418493D0();   // 0x00000001418493D0
extern void* g_0000000143BF71B8;   // 0x0000000143BF71B8

// 0x0000000141848E60
void* sub_0000000141848E60()
{
    if (!g_0000000143BF71B8)
    {
        sub_00000001418493D0();
    }

    return g_0000000143BF71B8;
}
