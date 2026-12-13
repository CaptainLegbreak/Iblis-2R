// A dynamic initializer: creates the global semaphore and registers its cleanup, or stops the process.

extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreExW(void* lpSemaphoreAttributes, long lInitialCount, long lMaximumCount, const wchar_t* lpName, unsigned long dwFlags, unsigned long dwDesiredAccess);
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415B9C30();   // 0x00000001415B9C30
extern void* g_0000000141E29F38;   // 0x0000000141E29F38
bool sub_0000000140BCE180(bool* pHandled);   // 0x0000000140BCE180
// iblis: differs here its result decides whether to break into the debugger
[[noreturn]] void sub_0000000140BD0500();   // 0x0000000140BD0500
// iblis: differs it terminates the process, so it never returns

// 0x000000014003EED0
void sub_000000014003EED0()
{
    g_0000000141E29F38 = CreateSemaphoreExW(0, 1, 0x7FFFFFFF, 0, 0, 0x1F0003);
    if (!g_0000000141E29F38)
    {
        bool bHandled = false;
        if (sub_0000000140BCE180(&bHandled))
            __debugbreak();
        sub_0000000140BD0500();
    }
    atexit(sub_00000001415B9C30);
}
