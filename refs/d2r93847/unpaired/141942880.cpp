// Returns the instance at 0x143BFA098, creating it first (0x141942910) when there is none yet.

void sub_0000000141942910();   // 0x0000000141942910
extern void* g_0000000143BFA098;   // 0x0000000143BFA098

// 0x0000000141942880
void* sub_0000000141942880()
{
    if (!g_0000000143BFA098)
    {
        sub_0000000141942910();
    }

    return g_0000000143BFA098;
}
