// Returns the instance at 0x143BFAE58, creating it first (0x141AA2F80) when there is none yet.

void sub_0000000141AA2F80();   // 0x0000000141AA2F80
extern void* g_0000000143BFAE58;   // 0x0000000143BFAE58

// 0x0000000141AA2E60
void* sub_0000000141AA2E60()
{
    if (!g_0000000143BFAE58)
    {
        sub_0000000141AA2F80();
    }

    return g_0000000143BFAE58;
}
