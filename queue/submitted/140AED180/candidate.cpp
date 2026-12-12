// Runs and clears each registered shutdown callback in the 30-slot table.
typedef void (*Callback_0000000140AED180)();

extern Callback_0000000140AED180 g_0000000141F260C0[30];   // 0x0000000141F260C0

// 0x0000000140AED180
bool sub_0000000140AED180()
{
    for (int i = 0; i < 30; ++i)
    {
        if (g_0000000141F260C0[i])
        {
            g_0000000141F260C0[i]();
            g_0000000141F260C0[i] = 0;
        }
    }
    return true;
}
