union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);

struct Timer_1413736B0 { char pad[0x38]; long long nStart; void Start(); };

// 0x00000001413736B0
void Timer_1413736B0::Start()
{
    _LARGE_INTEGER li;
    QueryPerformanceCounter(&li);
    nStart = li.QuadPart;
}
