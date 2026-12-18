// Returns the instance at 0x143BFB030, creating it first (0x141ACA9B0) when there is none yet.

void sub_0000000141ACA9B0();   // 0x0000000141ACA9B0
extern void* g_0000000143BFB030;   // 0x0000000143BFB030

// 0x0000000141ACA950
void* sub_0000000141ACA950()
{
    if (!g_0000000143BFB030)
    {
        sub_0000000141ACA9B0();
    }

    return g_0000000143BFB030;
}
