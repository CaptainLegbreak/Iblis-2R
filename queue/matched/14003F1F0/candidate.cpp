extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

extern _RTL_SRWLOCK g_0000000141C1BF08;   // 0x0000000141C1BF08
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
extern void* g_000000014164FF08[];   // 0x000000014164FF08
void sub_000000014152B720();   // 0x000000014152B720

// 0x000000014003F1F0
int sub_000000014003F1F0()
{
	InitializeSRWLock(&g_0000000141C1BF08);
	// The allocator's vtable is stored after its lock is set up.
	*reinterpret_cast<const void**>((char*)&allocator) = (const char*)g_000000014164FF08;
	return atexit(sub_000000014152B720);
}
