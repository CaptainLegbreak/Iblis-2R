// Returns the instance at 0x143BFB1D8, creating it first (0x141AE64F0) when there is none yet.

void sub_0000000141AE64F0();   // 0x0000000141AE64F0
extern void* g_0000000143BFB1D8;   // 0x0000000143BFB1D8

// 0x0000000141AE64C0
void* sub_0000000141AE64C0()
{
    if (!g_0000000143BFB1D8)
    {
        sub_0000000141AE64F0();
    }

    return g_0000000143BFB1D8;
}
