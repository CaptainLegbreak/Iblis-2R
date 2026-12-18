// Returns the instance at 0x143BF71A0, creating it first (0x1418493D0) when there is none yet.

void sub_00000001418493D0();   // 0x00000001418493D0
extern void* g_0000000143BF71A0;   // 0x0000000143BF71A0

// 0x0000000141848E00
void* sub_0000000141848E00()
{
    if (!g_0000000143BF71A0)
    {
        sub_00000001418493D0();
    }

    return g_0000000143BF71A0;
}
