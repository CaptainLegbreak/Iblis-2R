// Returns the instance at 0x143BF8B38, creating it first (0x1418D39F0) when there is none yet.

void sub_00000001418D39F0();   // 0x00000001418D39F0
extern void* g_0000000143BF8B38;   // 0x0000000143BF8B38

// 0x00000001418D3840
void* sub_00000001418D3840()
{
    if (!g_0000000143BF8B38)
    {
        sub_00000001418D39F0();
    }

    return g_0000000143BF8B38;
}
