// Returns the instance at 0x143BF8280, creating it first (0x141898E20) when there is none yet.

void sub_0000000141898E20();   // 0x0000000141898E20
extern void* g_0000000143BF8280;   // 0x0000000143BF8280

// 0x0000000141898DF0
void* sub_0000000141898DF0()
{
    if (!g_0000000143BF8280)
    {
        sub_0000000141898E20();
    }

    return g_0000000143BF8280;
}
