union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);

struct sub_000000014078EB90Strc
{
    void* pUnk0;
    long long nStart;
    long long nElapsed;
};

// 0x000000014078EB90
void sub_000000014078EB90(sub_000000014078EB90Strc* p)
{
    p->nElapsed = 0;
    _LARGE_INTEGER li;
    QueryPerformanceCounter(&li);
    p->nStart = li.QuadPart;
}
