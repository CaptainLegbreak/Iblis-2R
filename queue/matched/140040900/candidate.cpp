// A dynamic initializer: initializes a global slim reader/writer lock and registers its (empty) destructor.

struct _RTL_SRWLOCK_STUB { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK_STUB* SRWLock);

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
extern _RTL_SRWLOCK_STUB g_0000000141E4EB90;   // 0x0000000141E4EB90
void sub_00000001415BE300();   // 0x00000001415BB6C0

// 0x0000000140040900
void sub_0000000140040900()
{
    InitializeSRWLock(&g_0000000141E4EB90);
    atexit(sub_00000001415BE300);
}
