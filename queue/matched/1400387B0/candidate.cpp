extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

extern _RTL_SRWLOCK g_0000000141A87EE0;   // 0x0000000141A87EE0
struct FaceAllocator_1406CEB50;
extern FaceAllocator_1406CEB50 g_0000000141A87EB8;   // 0x0000000141A87EB8
extern void* g_000000014173CB78[];   // 0x000000014173CB78
void sub_00000001415B6660();   // 0x00000001415B6660

// 0x00000001400387B0
int sub_00000001400387B0()
{
	InitializeSRWLock(&g_0000000141A87EE0);
	// The allocator's vtable is stored after its lock is set up.
	*reinterpret_cast<const void**>(&g_0000000141A87EB8) = (const char*)g_000000014173CB78;
	return atexit(sub_00000001415B6660);
}
