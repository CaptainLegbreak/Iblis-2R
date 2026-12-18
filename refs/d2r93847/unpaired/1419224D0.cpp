// Returns the instance at 0x143BF9998, creating it first (0x1419225F0) when there is none yet.

void sub_00000001419225F0();   // 0x00000001419225F0
extern void* g_0000000143BF9998;   // 0x0000000143BF9998

// 0x00000001419224D0
void* sub_00000001419224D0()
{
    if (!g_0000000143BF9998)
    {
        sub_00000001419225F0();
    }

    return g_0000000143BF9998;
}
