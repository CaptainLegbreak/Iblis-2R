// Runs and clears each registered shutdown callback in the 30-slot table.
typedef void (*Callback_0000000140A733F0)();

extern Callback_0000000140A733F0 g_0000000141E36E50[30];   // 0x0000000141E36E50

// 0x0000000140A733F0
bool sub_0000000140A733F0()
{
    for (int i = 0; i < 30; ++i)
    {
        if (g_0000000141E36E50[i])
        {
            g_0000000141E36E50[i]();
            g_0000000141E36E50[i] = 0;
        }
    }
    return true;
}
