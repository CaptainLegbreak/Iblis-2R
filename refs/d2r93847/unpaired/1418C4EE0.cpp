// Returns the instance at 0x143BF89D0, creating it first (0x1418C4FA0) when there is none yet.

void sub_00000001418C4FA0();   // 0x00000001418C4FA0
extern void* g_0000000143BF89D0;   // 0x0000000143BF89D0

// 0x00000001418C4EE0
void* sub_00000001418C4EE0()
{
    if (!g_0000000143BF89D0)
    {
        sub_00000001418C4FA0();
    }

    return g_0000000143BF89D0;
}
