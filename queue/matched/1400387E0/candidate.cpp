// Ported by tools/clone_port.py from the verified 0x000000014002ECB0 (sub_000000014002ECB0): the same code once relocations are masked.
extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

extern _RTL_SRWLOCK g_0000000141E28FD8; // 0x0000000141E28FD8
void sub_00000001415B6670(); // 0x00000001415B6670

// 0x00000001400387E0
int sub_00000001400387E0()
{
    InitializeSRWLock(&g_0000000141E28FD8);
    return atexit(sub_00000001415B6670);
}
