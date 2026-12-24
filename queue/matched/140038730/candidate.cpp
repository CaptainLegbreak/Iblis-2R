// Ported by tools/clone_port.py from the verified 0x000000014002EB30 (sub_000000014002EB30): the same code once relocations are masked.
extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

extern _RTL_SRWLOCK g_0000000141D39D58; // 0x0000000141D39D58
void sub_0000000141527EF0(); // 0x0000000141527EF0

// 0x0000000140038730
int sub_0000000140038730()
{
    InitializeSRWLock(&g_0000000141D39D58);
    return atexit(sub_0000000141527EF0);
}
