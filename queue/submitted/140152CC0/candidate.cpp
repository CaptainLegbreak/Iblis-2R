union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);

typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38

struct Timestamp_140152CC0
{
    unsigned long long nNanoseconds;
    Timestamp_140152CC0(unsigned long long n) : nNanoseconds(n) {}
};

// 0x0000000140152CC0
Timestamp_140152CC0 sub_0000000140152CC0()
{
    _LARGE_INTEGER li;
    QueryPerformanceCounter(&li);
    unsigned long long nCount = li.QuadPart;
    unsigned long long nFrequency = g_0000000141D1CA38();
    unsigned long long nWhole = nCount / nFrequency;
    unsigned long long nPart = nCount % nFrequency;
    return Timestamp_140152CC0(nWhole * 1000000000 + nPart * 1000000000 / nFrequency);
}
