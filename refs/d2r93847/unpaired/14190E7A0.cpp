// Returns the instance at 0x143BF9658, creating it first (0x14190E7D0) when there is none yet.

void sub_000000014190E7D0();   // 0x000000014190E7D0
extern void* g_0000000143BF9658;   // 0x0000000143BF9658

// 0x000000014190E7A0
void* sub_000000014190E7A0()
{
    if (!g_0000000143BF9658)
    {
        sub_000000014190E7D0();
    }

    return g_0000000143BF9658;
}
