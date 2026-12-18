// Returns the instance at 0x143BF7898, creating it first (0x1418630B0) when there is none yet.

void sub_00000001418630B0();   // 0x00000001418630B0
extern void* g_0000000143BF7898;   // 0x0000000143BF7898

// 0x0000000141863010
void* sub_0000000141863010()
{
    if (!g_0000000143BF7898)
    {
        sub_00000001418630B0();
    }

    return g_0000000143BF7898;
}
