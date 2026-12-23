// A dynamic initializer: initializes a global slim reader/writer lock and registers its (empty) destructor.

struct _RTL_SRWLOCK_STUB { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK_STUB* SRWLock);

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
extern _RTL_SRWLOCK_STUB g_0000000141E28F10;   // 0x0000000141E28F10
void sub_00000001415BE300();   // 0x00000001415B60B0

// 0x00000001400384F0
void sub_00000001400384F0()
{
    InitializeSRWLock(&g_0000000141E28F10);
    atexit(sub_00000001415BE300);
}
