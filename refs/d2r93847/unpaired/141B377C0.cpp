// Returns the instance at 0x143BFB460, creating it first (0x141B37C80) when there is none yet.

void sub_0000000141B37C80();   // 0x0000000141B37C80
extern void* g_0000000143BFB460;   // 0x0000000143BFB460

// 0x0000000141B377C0
void* sub_0000000141B377C0()
{
    if (!g_0000000143BFB460)
    {
        sub_0000000141B37C80();
    }

    return g_0000000143BFB460;
}
