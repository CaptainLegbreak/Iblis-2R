// Returns the instance at 0x143BFA088, creating it first (0x141942910) when there is none yet.

void sub_0000000141942910();   // 0x0000000141942910
extern void* g_0000000143BFA088;   // 0x0000000143BFA088

// 0x00000001419428E0
void* sub_00000001419428E0()
{
    if (!g_0000000143BFA088)
    {
        sub_0000000141942910();
    }

    return g_0000000143BFA088;
}
