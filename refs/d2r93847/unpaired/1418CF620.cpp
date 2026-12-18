// Returns the instance at 0x143BF8A30, creating it first (0x1418CF6C0) when there is none yet.

void sub_00000001418CF6C0();   // 0x00000001418CF6C0
extern void* g_0000000143BF8A30;   // 0x0000000143BF8A30

// 0x00000001418CF620
void* sub_00000001418CF620()
{
    if (!g_0000000143BF8A30)
    {
        sub_00000001418CF6C0();
    }

    return g_0000000143BF8A30;
}
