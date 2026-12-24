// Ported by tools/clone_port.py from the verified 0x000000014002EB30 (sub_000000014002EB30): the same code once relocations are masked.
extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

extern _RTL_SRWLOCK g_0000000141D60520; // 0x0000000141D60520
void sub_000000014152DEB0(); // 0x000000014152DEB0

// 0x0000000140042250
int sub_0000000140042250()
{
    InitializeSRWLock(&g_0000000141D60520);
    return atexit(sub_000000014152DEB0);
}
