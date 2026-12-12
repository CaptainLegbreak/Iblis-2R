extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

extern _RTL_SRWLOCK g_0000000141E16968; // 0x0000000141E16968
void sub_00000001415B5360(); // 0x00000001415B5360

// 0x0000000140036F90
int sub_0000000140036F90()
{
    InitializeSRWLock(&g_0000000141E16968);
    return atexit(sub_00000001415B5360);
}
