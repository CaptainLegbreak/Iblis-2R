// Returns the instance at 0x143BFCD98, creating it first (0x141BAB3B0) when there is none yet.

void sub_0000000141BAB3B0();   // 0x0000000141BAB3B0
extern void* g_0000000143BFCD98;   // 0x0000000143BFCD98

// 0x0000000141BAB380
void* sub_0000000141BAB380()
{
    if (!g_0000000143BFCD98)
    {
        sub_0000000141BAB3B0();
    }

    return g_0000000143BFCD98;
}
