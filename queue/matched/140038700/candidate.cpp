extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

extern _RTL_SRWLOCK g_0000000141998CE0;   // 0x0000000141998CE0
struct FaceAllocator_14065EFB0;
extern FaceAllocator_14065EFB0 g_0000000141998CB8;   // 0x0000000141998CB8
extern void* g_000000014164FF08[];   // 0x000000014164FF08
void sub_0000000141527EE0();   // 0x0000000141527EE0

// 0x0000000140038700
int sub_0000000140038700()
{
	InitializeSRWLock(&g_0000000141998CE0);
	// The allocator's vtable is stored after its lock is set up.
	*reinterpret_cast<const void**>(&g_0000000141998CB8) = (const char*)g_000000014164FF08;
	return atexit(sub_0000000141527EE0);
}
