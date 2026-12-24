extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

extern _RTL_SRWLOCK g_0000000141C1BED8;   // 0x0000000141C1BED8
struct sub_00000001405DBF60_Object;
extern sub_00000001405DBF60_Object g_0000000141C1BEB0;   // 0x0000000141C1BEB0
extern void* g_000000014164FF08[];   // 0x000000014164FF08
void sub_000000014152B4D0();   // 0x000000014152B4D0

// 0x000000014003EEB0
int sub_000000014003EEB0()
{
	InitializeSRWLock(&g_0000000141C1BED8);
	// The allocator's vtable is stored after its lock is set up.
	*reinterpret_cast<const void**>(&g_0000000141C1BEB0) = (const char*)g_000000014164FF08;
	return atexit(sub_000000014152B4D0);
}
