// Returns the instance at 0x143BFB320, creating it first (0x141AEF5C0) when there is none yet.

void sub_0000000141AEF5C0();   // 0x0000000141AEF5C0
extern void* g_0000000143BFB320;   // 0x0000000143BFB320

// 0x0000000141AEF560
void* sub_0000000141AEF560()
{
    if (!g_0000000143BFB320)
    {
        sub_0000000141AEF5C0();
    }

    return g_0000000143BFB320;
}
