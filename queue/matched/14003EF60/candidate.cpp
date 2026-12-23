extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

extern _RTL_SRWLOCK g_0000000141D0B0F8;   // 0x0000000141D0B0F8
struct sub_000000014064B710_Object;
extern sub_000000014064B710_Object g_0000000141D0B0D0;   // 0x0000000141D0B0D0
extern void* g_000000014173CB78[];   // 0x000000014173CB78
void sub_00000001415B9C70();   // 0x00000001415B9C70

// 0x000000014003EF60
int sub_000000014003EF60()
{
	InitializeSRWLock(&g_0000000141D0B0F8);
	// The allocator's vtable is stored after its lock is set up.
	*reinterpret_cast<const void**>(&g_0000000141D0B0D0) = (const char*)g_000000014173CB78;
	return atexit(sub_00000001415B9C70);
}
