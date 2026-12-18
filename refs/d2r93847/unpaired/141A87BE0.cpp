// Returns the instance at 0x143BFACA0, creating it first (0x141A87C40) when there is none yet.

void sub_0000000141A87C40();   // 0x0000000141A87C40
extern void* g_0000000143BFACA0;   // 0x0000000143BFACA0

// 0x0000000141A87BE0
void* sub_0000000141A87BE0()
{
    if (!g_0000000143BFACA0)
    {
        sub_0000000141A87C40();
    }

    return g_0000000143BFACA0;
}
