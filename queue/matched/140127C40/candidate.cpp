union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);

typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

struct Timestamp_140127C40
{
    unsigned long long nNanoseconds;
    Timestamp_140127C40(unsigned long long n) : nNanoseconds(n) {}
};

// 0x0000000140127C40
Timestamp_140127C40 sub_0000000140127C40()
{
    _LARGE_INTEGER li;
    QueryPerformanceCounter(&li);
    unsigned long long nCount = li.QuadPart;
    unsigned long long nFrequency = g_0000000141C2D860();
    unsigned long long nWhole = nCount / nFrequency;
    unsigned long long nPart = nCount % nFrequency;
    return Timestamp_140127C40(nWhole * 1000000000 + nPart * 1000000000 / nFrequency);
}
