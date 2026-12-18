// Performance-counter frequency, read once and cached in 0x1435B3D20. Written from the disassembly.

extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(long long* pFrequency);
extern long long g_00000001435B3D20;   // 0x00000001435B3D20

// 0x00000001412ADB94
long long sub_00000001412ADB94()
{
    if (!g_00000001435B3D20)
    {
        long long nFrequency;
        QueryPerformanceFrequency(&nFrequency);
        g_00000001435B3D20 = nFrequency;
    }

    return g_00000001435B3D20;
}
