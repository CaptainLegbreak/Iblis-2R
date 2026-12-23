extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

extern _RTL_SRWLOCK g_0000000141A85EE8;   // 0x0000000141A85EE8
extern char g_0000000141A85EC0[];   // 0x0000000141A85EC0
extern void* g_000000014173CB78[];   // 0x000000014173CB78
void sub_00000001415B6110();   // 0x00000001415B6110

// 0x0000000140038540
int sub_0000000140038540()
{
	InitializeSRWLock(&g_0000000141A85EE8);
	// The allocator's vtable is stored after its lock is set up.
	*reinterpret_cast<const void**>(g_0000000141A85EC0) = (const char*)g_000000014173CB78;
	return atexit(sub_00000001415B6110);
}
