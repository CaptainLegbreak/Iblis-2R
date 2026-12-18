// Returns the instance at 0x143BFB140, creating it first (0x141ADBA50) when there is none yet.

void sub_0000000141ADBA50();   // 0x0000000141ADBA50
extern void* g_0000000143BFB140;   // 0x0000000143BFB140

// 0x0000000141ADB6C0
void* sub_0000000141ADB6C0()
{
    if (!g_0000000143BFB140)
    {
        sub_0000000141ADBA50();
    }

    return g_0000000143BFB140;
}
