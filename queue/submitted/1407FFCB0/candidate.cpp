union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);

struct sub_00000001407FFCB0Strc
{
    void* pUnk0;
    long long nStart;
    long long nElapsed;
};

// 0x00000001407FFCB0
void sub_00000001407FFCB0(sub_00000001407FFCB0Strc* p)
{
    p->nElapsed = 0;
    _LARGE_INTEGER li;
    QueryPerformanceCounter(&li);
    p->nStart = li.QuadPart;
}
