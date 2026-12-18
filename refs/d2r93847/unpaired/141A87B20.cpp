// Returns the instance at 0x143BFAC80, creating it first (0x141A87C40) when there is none yet.

void sub_0000000141A87C40();   // 0x0000000141A87C40
extern void* g_0000000143BFAC80;   // 0x0000000143BFAC80

// 0x0000000141A87B20
void* sub_0000000141A87B20()
{
    if (!g_0000000143BFAC80)
    {
        sub_0000000141A87C40();
    }

    return g_0000000143BFAC80;
}
