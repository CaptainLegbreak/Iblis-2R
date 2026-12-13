typedef __int64 (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38; // 0x0000000141D1CA38
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(__int64*);
extern int g_00000001419E95C0; // 0x00000001419E95C0
extern float g_00000001419E95C8; // 0x00000001419E95C8
extern unsigned __int64 g_00000001419E95D0; // 0x00000001419E95D0

// 0x0000000140160F80
void sub_0000000140160F80()
{
    __int64 counter;
    QueryPerformanceCounter(&counter);
    unsigned __int64 ticks = counter;
    unsigned __int64 frequency = g_0000000141D1CA38();
    unsigned __int64 now = (ticks / frequency) * 1000000000 + (ticks % frequency) * 1000000000 / frequency;
    g_00000001419E95D0 = now;
    if (g_00000001419E95C0 == 3)
        g_00000001419E95C8 = 0.0f;
    else if (g_00000001419E95C0 == 1)
        g_00000001419E95C8 = 1.0f - g_00000001419E95C8;
    else
        return;
    g_00000001419E95C0 = 2;
}
