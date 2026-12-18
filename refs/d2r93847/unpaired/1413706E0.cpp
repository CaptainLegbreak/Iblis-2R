// Returns the instance at 0x1435E0E40, creating it first (0x141370710) when there is none yet.

void sub_0000000141370710();   // 0x0000000141370710
extern void* g_00000001435E0E40;   // 0x00000001435E0E40

// 0x00000001413706E0
void* sub_00000001413706E0()
{
    if (!g_00000001435E0E40)
    {
        sub_0000000141370710();
    }

    return g_00000001435E0E40;
}
