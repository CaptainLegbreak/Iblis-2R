// Returns the instance at 0x143BFAF50, creating it first (0x141AB6180) when there is none yet.

void sub_0000000141AB6180();   // 0x0000000141AB6180
extern void* g_0000000143BFAF50;   // 0x0000000143BFAF50

// 0x0000000141AB6120
void* sub_0000000141AB6120()
{
    if (!g_0000000143BFAF50)
    {
        sub_0000000141AB6180();
    }

    return g_0000000143BFAF50;
}
