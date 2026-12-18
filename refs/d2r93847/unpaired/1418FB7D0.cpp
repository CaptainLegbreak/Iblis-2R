// Returns the instance at 0x143BF9210, creating it first (0x1418FB8E0) when there is none yet.

void sub_00000001418FB8E0();   // 0x00000001418FB8E0
extern void* g_0000000143BF9210;   // 0x0000000143BF9210

// 0x00000001418FB7D0
void* sub_00000001418FB7D0()
{
    if (!g_0000000143BF9210)
    {
        sub_00000001418FB8E0();
    }

    return g_0000000143BF9210;
}
