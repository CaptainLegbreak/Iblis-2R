extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

extern _RTL_SRWLOCK g_0000000141D0B128;   // 0x0000000141D0B128
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
extern void* g_000000014173CB78[];   // 0x000000014173CB78
void sub_00000001415B9EC0();   // 0x00000001415B9EC0

// 0x000000014003F2A0
int sub_000000014003F2A0()
{
	InitializeSRWLock(&g_0000000141D0B128);
	// The allocator's vtable is stored after its lock is set up.
	*reinterpret_cast<const void**>((char*)&allocator) = (const char*)g_000000014173CB78;
	return atexit(sub_00000001415B9EC0);
}
