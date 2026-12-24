extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

extern _RTL_SRWLOCK g_0000000141D262E8; // 0x0000000141D262E8
void sub_0000000141524C70(); // 0x0000000141524C70

// 0x0000000140033FB0
int sub_0000000140033FB0()
{
    InitializeSRWLock(&g_0000000141D262E8);
    return atexit(sub_0000000141524C70);
}
