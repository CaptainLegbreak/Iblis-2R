union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);

struct Timer_1412E4A00 { char pad[0x38]; long long nStart; void Start(); };

// 0x00000001412E4A00
void Timer_1412E4A00::Start()
{
    _LARGE_INTEGER li;
    QueryPerformanceCounter(&li);
    nStart = li.QuadPart;
}
