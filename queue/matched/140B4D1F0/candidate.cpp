// First call of the timer-frequency getter: asks Windows once, caches the answer and switches the getter to the
// cached one.
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(long long* pFrequency);
long long sub_0000000140B4D1E0();   // 0x0000000140B4D1E0
extern volatile long long g_0000000141E3F520;   // 0x0000000141E3F520
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

// 0x0000000140B4D1F0
long long sub_0000000140B4D1F0()
{
    long long nFrequency;
    QueryPerformanceFrequency(&nFrequency);
    g_0000000141E3F520 = nFrequency;
    g_0000000141C2D860 = sub_0000000140B4D1E0;
    return g_0000000141E3F520;
}
