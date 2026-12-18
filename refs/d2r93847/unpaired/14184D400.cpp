// Returns the instance at 0x143BF73D0, creating it first (0x14184D4A0) when there is none yet.

void sub_000000014184D4A0();   // 0x000000014184D4A0
extern void* g_0000000143BF73D0;   // 0x0000000143BF73D0

// 0x000000014184D400
void* sub_000000014184D400()
{
    if (!g_0000000143BF73D0)
    {
        sub_000000014184D4A0();
    }

    return g_0000000143BF73D0;
}
