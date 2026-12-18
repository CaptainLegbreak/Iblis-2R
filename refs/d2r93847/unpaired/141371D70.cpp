// Returns the instance at 0x1435E0EC0, creating it first (0x141371DA0) when there is none yet.

void sub_0000000141371DA0();   // 0x0000000141371DA0
extern void* g_00000001435E0EC0;   // 0x00000001435E0EC0

// 0x0000000141371D70
void* sub_0000000141371D70()
{
    if (!g_00000001435E0EC0)
    {
        sub_0000000141371DA0();
    }

    return g_00000001435E0EC0;
}
