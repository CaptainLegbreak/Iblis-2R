extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

extern _RTL_SRWLOCK g_0000000141E128B8; // 0x0000000141E128B8
void sub_00000001415B0D60(); // 0x00000001415B0D60

// 0x00000001400301C0
int sub_00000001400301C0()
{
    InitializeSRWLock(&g_0000000141E128B8);
    return atexit(sub_00000001415B0D60);
}
