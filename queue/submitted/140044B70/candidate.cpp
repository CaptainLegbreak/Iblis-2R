// Dynamic initializer (the compiler's ??__E symbol) of a file-scope critical section: initializes it and registers
// its destructor (??__F) with atexit.

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
extern char g_0000000141E53170[40];   // 0x0000000141E53170
void sub_00000001415BDAF0();   // 0x00000001415BDAF0

// 0x0000000140044B70
void sub_0000000140044B70()
{
    InitializeCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(g_0000000141E53170));
    atexit(sub_00000001415BDAF0);
}
