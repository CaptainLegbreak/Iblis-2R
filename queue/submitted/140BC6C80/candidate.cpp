// First call of the timer-frequency getter: asks Windows once, caches the answer and switches the getter to the
// cached one.
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(long long* pFrequency);
long long sub_0000000140BC6C70();   // 0x0000000140BC6C70
extern volatile long long g_0000000141F2E790;   // 0x0000000141F2E790
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38

// 0x0000000140BC6C80
long long sub_0000000140BC6C80()
{
    long long nFrequency;
    QueryPerformanceFrequency(&nFrequency);
    g_0000000141F2E790 = nFrequency;
    g_0000000141D1CA38 = sub_0000000140BC6C70;
    return g_0000000141F2E790;
}
