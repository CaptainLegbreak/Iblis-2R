// Returns the instance at 0x143BF8BF8, creating it first (0x1418D5D90) when there is none yet.

void sub_00000001418D5D90();   // 0x00000001418D5D90
extern void* g_0000000143BF8BF8;   // 0x0000000143BF8BF8

// 0x00000001418D5D30
void* sub_00000001418D5D30()
{
    if (!g_0000000143BF8BF8)
    {
        sub_00000001418D5D90();
    }

    return g_0000000143BF8BF8;
}
