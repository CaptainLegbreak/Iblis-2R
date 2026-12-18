// Returns the instance at 0x143BFB458, creating it first (0x141B37C80) when there is none yet.

void sub_0000000141B37C80();   // 0x0000000141B37C80
extern void* g_0000000143BFB458;   // 0x0000000143BFB458

// 0x0000000141B37790
void* sub_0000000141B37790()
{
    if (!g_0000000143BFB458)
    {
        sub_0000000141B37C80();
    }

    return g_0000000143BFB458;
}
