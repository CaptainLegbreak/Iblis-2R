// Returns the instance at 0x143BFB178, creating it first (0x141ADBA50) when there is none yet.

void sub_0000000141ADBA50();   // 0x0000000141ADBA50
extern void* g_0000000143BFB178;   // 0x0000000143BFB178

// 0x0000000141ADB720
void* sub_0000000141ADB720()
{
    if (!g_0000000143BFB178)
    {
        sub_0000000141ADBA50();
    }

    return g_0000000143BFB178;
}
