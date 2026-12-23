// A dynamic initializer: initializes a global slim reader/writer lock and registers its (empty) destructor.

struct _RTL_SRWLOCK_STUB { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK_STUB* SRWLock);

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
extern _RTL_SRWLOCK_STUB g_0000000141E2A0D0;   // 0x0000000141E2A0D0
void sub_00000001415BE300();   // 0x00000001415B9C40

// 0x000000014003EF30
void sub_000000014003EF30()
{
    InitializeSRWLock(&g_0000000141E2A0D0);
    atexit(sub_00000001415BE300);
}
