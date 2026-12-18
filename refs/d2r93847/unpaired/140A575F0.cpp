// The performance counter (QueryPerformanceCounter).

extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(long long* pCount);

// 0x0000000140A575F0
long long sub_0000000140A575F0()
{
    long long nCount;
    QueryPerformanceCounter(&nCount);
    return nCount;
}
