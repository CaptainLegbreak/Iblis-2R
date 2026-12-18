// Returns the instance at 0x143BFAC18, creating it first (0x141A83CD0) when there is none yet.

void sub_0000000141A83CD0();   // 0x0000000141A83CD0
extern void* g_0000000143BFAC18;   // 0x0000000143BFAC18

// 0x0000000141A83C10
void* sub_0000000141A83C10()
{
    if (!g_0000000143BFAC18)
    {
        sub_0000000141A83CD0();
    }

    return g_0000000143BFAC18;
}
