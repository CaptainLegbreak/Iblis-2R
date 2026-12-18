// Returns the instance at 0x143BFB4A8, creating it first (0x141B37C80) when there is none yet.

void sub_0000000141B37C80();   // 0x0000000141B37C80
extern void* g_0000000143BFB4A8;   // 0x0000000143BFB4A8

// 0x0000000141B37850
void* sub_0000000141B37850()
{
    if (!g_0000000143BFB4A8)
    {
        sub_0000000141B37C80();
    }

    return g_0000000143BFB4A8;
}
