union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);

typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38

struct Timestamp_1414F8850
{
    unsigned long long nNanoseconds;
};

// 0x00000001414F8850
Timestamp_1414F8850* sub_00000001414F8850(void* pClock, Timestamp_1414F8850* pOut)
{
    _LARGE_INTEGER li;
    QueryPerformanceCounter(&li);
    unsigned long long nCount = li.QuadPart;
    unsigned long long nFrequency = g_0000000141D1CA38();
    unsigned long long nWhole = nCount / nFrequency;
    unsigned long long nPart = nCount % nFrequency;
    pOut->nNanoseconds = nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
    return pOut;
}
