// Returns the instance at 0x143BFCDB8, creating it first (0x141BABAA0) when there is none yet.

void sub_0000000141BABAA0();   // 0x0000000141BABAA0
extern void* g_0000000143BFCDB8;   // 0x0000000143BFCDB8

// 0x0000000141BABA70
void* sub_0000000141BABA70()
{
    if (!g_0000000143BFCDB8)
    {
        sub_0000000141BABAA0();
    }

    return g_0000000143BFCDB8;
}
