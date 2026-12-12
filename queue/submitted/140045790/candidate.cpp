// A dynamic initializer: initializes a global slim reader/writer lock and registers its (empty) destructor.

struct _RTL_SRWLOCK_STUB { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK_STUB* SRWLock);

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
extern _RTL_SRWLOCK_STUB g_0000000141E53758;   // 0x0000000141E53758
void sub_00000001415BE220();   // 0x00000001415BE220

// 0x0000000140045790
void sub_0000000140045790()
{
    InitializeSRWLock(&g_0000000141E53758);
    atexit(sub_00000001415BE220);
}
