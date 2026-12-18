// Returns the instance at 0x143BF73E0, creating it first (0x14184D4A0) when there is none yet.

void sub_000000014184D4A0();   // 0x000000014184D4A0
extern void* g_0000000143BF73E0;   // 0x0000000143BF73E0

// 0x000000014184D3D0
void* sub_000000014184D3D0()
{
    if (!g_0000000143BF73E0)
    {
        sub_000000014184D4A0();
    }

    return g_0000000143BF73E0;
}
