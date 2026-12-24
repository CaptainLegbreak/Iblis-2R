union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* pCount);

typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

extern unsigned long long g_0000000141D3AED8;   // 0x0000000141D3AED8

// Stands for the compiler's dynamic initializer (??__E): the start time in nanoseconds.
// 0x000000014003F010
void sub_000000014003F010()
{
    _LARGE_INTEGER count;
    QueryPerformanceCounter(&count);
    unsigned long long nCount = count.QuadPart;
    unsigned long long nFrequency = static_cast<unsigned long long>(g_0000000141C2D860());
    g_0000000141D3AED8 = nCount / nFrequency * 1000000000 + nCount % nFrequency * 1000000000 / nFrequency;
}
