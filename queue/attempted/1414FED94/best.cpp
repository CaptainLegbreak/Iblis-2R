// The runtime's own lock-table teardown (vcruntime __vcrt_uninitialize_locks).
struct RTL_CRITICAL_SECTION_x64
{
    char data[40];
};

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(RTL_CRITICAL_SECTION_x64* lpCriticalSection);

// 0x0000000141C77170
extern RTL_CRITICAL_SECTION_x64 g_0000000141C77170[];
// 0x0000000141C773A0
extern unsigned long g_0000000141C773A0;

// 0x00000001414FED94
bool sub_00000001414FED94()
{
    for (unsigned long i = g_0000000141C773A0; i > 0; --i)
    {
        DeleteCriticalSection(&g_0000000141C77170[i - 1]);
        --g_0000000141C773A0;
    }
    return true;
}
