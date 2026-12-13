union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* pCount);

typedef long long (*sub_0000000141D1CA38_Fn)();
extern sub_0000000141D1CA38_Fn g_0000000141D1CA38;   // 0x0000000141D1CA38

extern unsigned long long g_0000000141E5AD78;   // 0x0000000141E5AD78

// Stands for the compiler's dynamic initializer (??__E): the start time in nanoseconds.
// 0x0000000140053610
void sub_0000000140053610()
{
    _LARGE_INTEGER count;
    QueryPerformanceCounter(&count);
    unsigned long long nCount = count.QuadPart;
    unsigned long long nFrequency = static_cast<unsigned long long>(g_0000000141D1CA38());
    g_0000000141E5AD78 = nCount / nFrequency * 1000000000 + nCount % nFrequency * 1000000000 / nFrequency;
}
