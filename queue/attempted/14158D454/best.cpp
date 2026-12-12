// The runtime's own lock-table teardown (vcruntime __vcrt_uninitialize_locks).
struct RTL_CRITICAL_SECTION_x64
{
    char data[40];
};

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(RTL_CRITICAL_SECTION_x64* lpCriticalSection);

// 0x0000000141D66370
extern RTL_CRITICAL_SECTION_x64 g_0000000141D66370[];
// 0x0000000141D665A0
extern unsigned long g_0000000141D665A0;

// 0x000000014158D454
bool sub_000000014158D454()
{
    for (unsigned long i = g_0000000141D665A0; i > 0; --i)
    {
        DeleteCriticalSection(&g_0000000141D66370[i - 1]);
        --g_0000000141D665A0;
    }
    return true;
}
