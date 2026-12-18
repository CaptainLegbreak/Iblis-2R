// Returns the instance at 0x143BFAED8, creating it first (0x141AAEA50) when there is none yet.

void sub_0000000141AAEA50();   // 0x0000000141AAEA50
extern void* g_0000000143BFAED8;   // 0x0000000143BFAED8

// 0x0000000141AAE930
void* sub_0000000141AAE930()
{
    if (!g_0000000143BFAED8)
    {
        sub_0000000141AAEA50();
    }

    return g_0000000143BFAED8;
}
