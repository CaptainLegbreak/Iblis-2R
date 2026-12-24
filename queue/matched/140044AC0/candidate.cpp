// A dynamic initializer: initializes a global slim reader/writer lock and registers its (empty) destructor.

struct _RTL_SRWLOCK_STUB { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK_STUB* SRWLock);

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
extern _RTL_SRWLOCK_STUB g_0000000141D63EC0;   // 0x0000000141D63EC0
void sub_000000014152FB60();   // 0x000000014152F350

// 0x0000000140044AC0
void sub_0000000140044AC0()
{
    InitializeSRWLock(&g_0000000141D63EC0);
    atexit(sub_000000014152FB60);
}
