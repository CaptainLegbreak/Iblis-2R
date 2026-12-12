// A dynamic initializer: initializes a global slim reader/writer lock and registers its (empty) destructor.

struct _RTL_SRWLOCK_STUB { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK_STUB* SRWLock);

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
extern _RTL_SRWLOCK_STUB g_0000000141E53750;   // 0x0000000141E53750
void sub_00000001415BE160();   // 0x00000001415BE160

// 0x0000000140045740
void sub_0000000140045740()
{
    InitializeSRWLock(&g_0000000141E53750);
    atexit(sub_00000001415BE160);
}
