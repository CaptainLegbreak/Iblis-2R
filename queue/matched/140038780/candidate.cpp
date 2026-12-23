extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

extern _RTL_SRWLOCK g_0000000141A87F40;   // 0x0000000141A87F40
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_000000014173CB78[];   // 0x000000014173CB78
void sub_00000001415B6650();   // 0x00000001415B6650

// 0x0000000140038780
int sub_0000000140038780()
{
	InitializeSRWLock(&g_0000000141A87F40);
	// The allocator's vtable is stored after its lock is set up.
	*reinterpret_cast<const void**>((char*)&g_0000000141A87F18) = (const char*)g_000000014173CB78;
	return atexit(sub_00000001415B6650);
}
