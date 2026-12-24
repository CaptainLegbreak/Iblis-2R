extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

extern _RTL_SRWLOCK g_0000000141996CE8;   // 0x0000000141996CE8
extern char g_0000000141996CC0[];   // 0x0000000141996CC0
extern void* g_000000014164FF08[];   // 0x000000014164FF08
void sub_0000000141527990();   // 0x0000000141527990

// 0x0000000140038490
int sub_0000000140038490()
{
	InitializeSRWLock(&g_0000000141996CE8);
	// The allocator's vtable is stored after its lock is set up.
	*reinterpret_cast<const void**>(g_0000000141996CC0) = (const char*)g_000000014164FF08;
	return atexit(sub_0000000141527990);
}
