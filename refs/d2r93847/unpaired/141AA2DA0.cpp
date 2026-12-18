// Returns the instance at 0x143BFAE08, creating it first (0x141AA2F80) when there is none yet.

void sub_0000000141AA2F80();   // 0x0000000141AA2F80
extern void* g_0000000143BFAE08;   // 0x0000000143BFAE08

// 0x0000000141AA2DA0
void* sub_0000000141AA2DA0()
{
    if (!g_0000000143BFAE08)
    {
        sub_0000000141AA2F80();
    }

    return g_0000000143BFAE08;
}
