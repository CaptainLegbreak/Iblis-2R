extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

extern _RTL_SRWLOCK g_0000000141998D40;   // 0x0000000141998D40
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_000000014164FF08[];   // 0x000000014164FF08
void sub_0000000141527ED0();   // 0x0000000141527ED0

// 0x00000001400386D0
int sub_00000001400386D0()
{
	InitializeSRWLock(&g_0000000141998D40);
	// The allocator's vtable is stored after its lock is set up.
	*reinterpret_cast<const void**>((char*)&g_0000000141998D18) = (const char*)g_000000014164FF08;
	return atexit(sub_0000000141527ED0);
}
