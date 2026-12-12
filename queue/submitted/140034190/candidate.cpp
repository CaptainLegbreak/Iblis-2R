extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

extern _RTL_SRWLOCK g_0000000141E15568; // 0x0000000141E15568
void sub_00000001415B33F0(); // 0x00000001415B33F0

// 0x0000000140034190
int sub_0000000140034190()
{
    InitializeSRWLock(&g_0000000141E15568);
    return atexit(sub_00000001415B33F0);
}
