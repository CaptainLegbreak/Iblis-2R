// Returns the instance at 0x143BFABE0, creating it first (0x141A80790) when there is none yet.

void sub_0000000141A80790();   // 0x0000000141A80790
extern void* g_0000000143BFABE0;   // 0x0000000143BFABE0

// 0x0000000141A80760
void* sub_0000000141A80760()
{
    if (!g_0000000143BFABE0)
    {
        sub_0000000141A80790();
    }

    return g_0000000143BFABE0;
}
