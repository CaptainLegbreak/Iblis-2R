// A dynamic initializer: creates the global semaphore and registers its cleanup, or stops the process.

extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreExW(void* lpSemaphoreAttributes, long lInitialCount, long lMaximumCount, const wchar_t* lpName, unsigned long dwFlags, unsigned long dwDesiredAccess);
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014152B490();   // 0x000000014152B490
extern void* g_0000000141D3ACB8;   // 0x0000000141D3ACB8
bool sub_0000000140B53590(bool* pHandled);   // 0x0000000140B53590
// iblis: differs here its result decides whether to break into the debugger
[[noreturn]] void sub_0000000140B55910();   // 0x0000000140B55910
// iblis: differs it terminates the process, so it never returns

// 0x000000014003EE20
void sub_000000014003EE20()
{
    g_0000000141D3ACB8 = CreateSemaphoreExW(0, 1, 0x7FFFFFFF, 0, 0, 0x1F0003);
    if (!g_0000000141D3ACB8)
    {
        bool bHandled = false;
        if (sub_0000000140B53590(&bHandled))
            __debugbreak();
        sub_0000000140B55910();
    }
    atexit(sub_000000014152B490);
}
