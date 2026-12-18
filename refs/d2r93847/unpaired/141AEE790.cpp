// Returns the instance at 0x143BFB2F8, creating it first (0x141AEE7F0) when there is none yet.

void sub_0000000141AEE7F0();   // 0x0000000141AEE7F0
extern void* g_0000000143BFB2F8;   // 0x0000000143BFB2F8

// 0x0000000141AEE790
void* sub_0000000141AEE790()
{
    if (!g_0000000143BFB2F8)
    {
        sub_0000000141AEE7F0();
    }

    return g_0000000143BFB2F8;
}
