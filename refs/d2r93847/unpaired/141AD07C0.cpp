// Returns the instance at 0x143BFB0D0, creating it first (0x141AD07F0) when there is none yet.

void sub_0000000141AD07F0();   // 0x0000000141AD07F0
extern void* g_0000000143BFB0D0;   // 0x0000000143BFB0D0

// 0x0000000141AD07C0
void* sub_0000000141AD07C0()
{
    if (!g_0000000143BFB0D0)
    {
        sub_0000000141AD07F0();
    }

    return g_0000000143BFB0D0;
}
