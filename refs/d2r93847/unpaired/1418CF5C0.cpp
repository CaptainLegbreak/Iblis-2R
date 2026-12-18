// Returns the instance at 0x143BF8A48, creating it first (0x1418CF6C0) when there is none yet.

void sub_00000001418CF6C0();   // 0x00000001418CF6C0
extern void* g_0000000143BF8A48;   // 0x0000000143BF8A48

// 0x00000001418CF5C0
void* sub_00000001418CF5C0()
{
    if (!g_0000000143BF8A48)
    {
        sub_00000001418CF6C0();
    }

    return g_0000000143BF8A48;
}
