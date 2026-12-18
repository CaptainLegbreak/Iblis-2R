// Returns the instance at 0x143BFB0B0, creating it first (0x141ACFAC0) when there is none yet.

void sub_0000000141ACFAC0();   // 0x0000000141ACFAC0
extern void* g_0000000143BFB0B0;   // 0x0000000143BFB0B0

// 0x0000000141ACFA00
void* sub_0000000141ACFA00()
{
    if (!g_0000000143BFB0B0)
    {
        sub_0000000141ACFAC0();
    }

    return g_0000000143BFB0B0;
}
