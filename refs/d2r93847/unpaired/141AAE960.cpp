// Returns the instance at 0x143BFAEE8, creating it first (0x141AAEA50) when there is none yet.

void sub_0000000141AAEA50();   // 0x0000000141AAEA50
extern void* g_0000000143BFAEE8;   // 0x0000000143BFAEE8

// 0x0000000141AAE960
void* sub_0000000141AAE960()
{
    if (!g_0000000143BFAEE8)
    {
        sub_0000000141AAEA50();
    }

    return g_0000000143BFAEE8;
}
