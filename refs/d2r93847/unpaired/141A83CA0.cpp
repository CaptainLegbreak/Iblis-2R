// Returns the instance at 0x143BFAC40, creating it first (0x141A83CD0) when there is none yet.

void sub_0000000141A83CD0();   // 0x0000000141A83CD0
extern void* g_0000000143BFAC40;   // 0x0000000143BFAC40

// 0x0000000141A83CA0
void* sub_0000000141A83CA0()
{
    if (!g_0000000143BFAC40)
    {
        sub_0000000141A83CD0();
    }

    return g_0000000143BFAC40;
}
