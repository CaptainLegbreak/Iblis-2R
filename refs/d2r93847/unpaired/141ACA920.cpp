// Returns the instance at 0x143BFB058, creating it first (0x141ACA9B0) when there is none yet.

void sub_0000000141ACA9B0();   // 0x0000000141ACA9B0
extern void* g_0000000143BFB058;   // 0x0000000143BFB058

// 0x0000000141ACA920
void* sub_0000000141ACA920()
{
    if (!g_0000000143BFB058)
    {
        sub_0000000141ACA9B0();
    }

    return g_0000000143BFB058;
}
