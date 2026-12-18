// Returns the instance at 0x143BFB468, creating it first (0x141B37C80) when there is none yet.

void sub_0000000141B37C80();   // 0x0000000141B37C80
extern void* g_0000000143BFB468;   // 0x0000000143BFB468

// 0x0000000141B37760
void* sub_0000000141B37760()
{
    if (!g_0000000143BFB468)
    {
        sub_0000000141B37C80();
    }

    return g_0000000143BFB468;
}
