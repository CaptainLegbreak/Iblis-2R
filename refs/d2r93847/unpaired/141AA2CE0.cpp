// Returns the instance at 0x143BFADF8, creating it first (0x141AA2F80) when there is none yet.

void sub_0000000141AA2F80();   // 0x0000000141AA2F80
extern void* g_0000000143BFADF8;   // 0x0000000143BFADF8

// 0x0000000141AA2CE0
void* sub_0000000141AA2CE0()
{
    if (!g_0000000143BFADF8)
    {
        sub_0000000141AA2F80();
    }

    return g_0000000143BFADF8;
}
