// Returns the instance at 0x143BFAF58, creating it first (0x141AB6180) when there is none yet.

void sub_0000000141AB6180();   // 0x0000000141AB6180
extern void* g_0000000143BFAF58;   // 0x0000000143BFAF58

// 0x0000000141AB6150
void* sub_0000000141AB6150()
{
    if (!g_0000000143BFAF58)
    {
        sub_0000000141AB6180();
    }

    return g_0000000143BFAF58;
}
