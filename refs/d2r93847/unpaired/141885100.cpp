// Returns the instance at 0x143BF7EA8, creating it first (0x141885130) when there is none yet.

void sub_0000000141885130();   // 0x0000000141885130
extern void* g_0000000143BF7EA8;   // 0x0000000143BF7EA8

// 0x0000000141885100
void* sub_0000000141885100()
{
    if (!g_0000000143BF7EA8)
    {
        sub_0000000141885130();
    }

    return g_0000000143BF7EA8;
}
