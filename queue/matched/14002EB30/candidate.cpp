extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

extern _RTL_SRWLOCK g_0000000141D22A80; // 0x0000000141D22A80
void sub_00000001415204A0(); // 0x00000001415204A0

// 0x000000014002EB30
int sub_000000014002EB30()
{
    InitializeSRWLock(&g_0000000141D22A80);
    return atexit(sub_00000001415204A0);
}
