union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);

typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

struct Timestamp_14146A220
{
    unsigned long long nNanoseconds;
};

// 0x000000014146A220
Timestamp_14146A220* sub_000000014146A220(void* pClock, Timestamp_14146A220* pOut)
{
    _LARGE_INTEGER li;
    QueryPerformanceCounter(&li);
    unsigned long long nCount = li.QuadPart;
    unsigned long long nFrequency = g_0000000141C2D860();
    unsigned long long nWhole = nCount / nFrequency;
    unsigned long long nPart = nCount % nFrequency;
    pOut->nNanoseconds = nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
    return pOut;
}
