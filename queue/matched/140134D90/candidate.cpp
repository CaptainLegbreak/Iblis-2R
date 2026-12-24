typedef __int64 (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860; // 0x0000000141C2D860
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(__int64*);
extern int g_0000000141DEBBA8; // 0x0000000141DEBBA8
extern float g_0000000141DEBBB0; // 0x0000000141DEBBB0
extern unsigned __int64 g_0000000141DEBBB8; // 0x0000000141DEBBB8

// 0x0000000140134D90
void sub_0000000140134D90()
{
    __int64 counter;
    QueryPerformanceCounter(&counter);
    unsigned __int64 ticks = counter;
    unsigned __int64 frequency = g_0000000141C2D860();
    unsigned __int64 now = (ticks / frequency) * 1000000000 + (ticks % frequency) * 1000000000 / frequency;
    g_0000000141DEBBB8 = now;
    if (g_0000000141DEBBA8 == 3)
        g_0000000141DEBBB0 = 0.0f;
    else if (g_0000000141DEBBA8 == 1)
        g_0000000141DEBBB0 = 1.0f - g_0000000141DEBBB0;
    else
        return;
    g_0000000141DEBBA8 = 2;
}
