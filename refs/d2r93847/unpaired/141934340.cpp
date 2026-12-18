// Returns the instance at 0x143BF9DD8, creating it first (0x141934370) when there is none yet.

void sub_0000000141934370();   // 0x0000000141934370
extern void* g_0000000143BF9DD8;   // 0x0000000143BF9DD8

// 0x0000000141934340
void* sub_0000000141934340()
{
    if (!g_0000000143BF9DD8)
    {
        sub_0000000141934370();
    }

    return g_0000000143BF9DD8;
}
