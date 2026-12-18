// Returns the instance at 0x143BFB158, creating it first (0x141ADBA50) when there is none yet.

void sub_0000000141ADBA50();   // 0x0000000141ADBA50
extern void* g_0000000143BFB158;   // 0x0000000143BFB158

// 0x0000000141ADB780
void* sub_0000000141ADB780()
{
    if (!g_0000000143BFB158)
    {
        sub_0000000141ADBA50();
    }

    return g_0000000143BFB158;
}
