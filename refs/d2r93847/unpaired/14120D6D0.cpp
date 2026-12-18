// Performance-counter frequency, read once and cached in 0x143562008. Written from the disassembly.

extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(long long* pFrequency);
extern long long g_0000000143562008;   // 0x0000000143562008

// 0x000000014120D6D0
long long sub_000000014120D6D0()
{
    if (!g_0000000143562008)
    {
        long long nFrequency;
        QueryPerformanceFrequency(&nFrequency);
        g_0000000143562008 = nFrequency;
    }

    return g_0000000143562008;
}
