// A dynamic initializer: initializes a global slim reader/writer lock and registers its (empty) destructor.

struct _RTL_SRWLOCK_STUB { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK_STUB* SRWLock);

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
extern _RTL_SRWLOCK_STUB g_0000000141D3AE20;   // 0x0000000141D3AE20
void sub_000000014152FB60();   // 0x000000014152B4A0

// 0x000000014003EE80
void sub_000000014003EE80()
{
    InitializeSRWLock(&g_0000000141D3AE20);
    atexit(sub_000000014152FB60);
}
