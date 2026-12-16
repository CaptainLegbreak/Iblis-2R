struct RTL_CRITICAL_SECTION_x64
{
    char data[40];
};

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(RTL_CRITICAL_SECTION_x64* lpCriticalSection);

extern RTL_CRITICAL_SECTION_x64 g_0000000141D661A0[];   // 0x0000000141D661A0
extern unsigned long g_0000000141D661C8;   // 0x0000000141D661C8

// 0x0000000141574F28
bool sub_0000000141574F28()
{
    for (unsigned long i = g_0000000141D661C8; i > 0; --i)
    {
        DeleteCriticalSection(&g_0000000141D661A0[i - 1]);
        --g_0000000141D661C8;
    }
    return true;
}
