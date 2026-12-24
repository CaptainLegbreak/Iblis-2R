struct RTL_CRITICAL_SECTION_x64
{
    char data[40];
};

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(RTL_CRITICAL_SECTION_x64* lpCriticalSection);

extern RTL_CRITICAL_SECTION_x64 g_0000000141C76FA0[];   // 0x0000000141C76FA0
extern unsigned long g_0000000141C76FC8;   // 0x0000000141C76FC8

// 0x00000001414E68E8
bool sub_00000001414E68E8()
{
    for (unsigned long i = g_0000000141C76FC8; i > 0; --i)
    {
        DeleteCriticalSection(&g_0000000141C76FA0[i - 1]);
        --g_0000000141C76FC8;
    }
    return true;
}
