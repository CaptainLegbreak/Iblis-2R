// Returns the instance at 0x143BFAF10, creating it first (0x141AAEA50) when there is none yet.

void sub_0000000141AAEA50();   // 0x0000000141AAEA50
extern void* g_0000000143BFAF10;   // 0x0000000143BFAF10

// 0x0000000141AAE900
void* sub_0000000141AAE900()
{
    if (!g_0000000143BFAF10)
    {
        sub_0000000141AAEA50();
    }

    return g_0000000143BFAF10;
}
