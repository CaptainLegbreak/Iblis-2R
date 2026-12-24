extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

struct Set_140077F70;
void sub_0000000140077F70(Set_140077F70* pMap, unsigned long long nRequested);   // 0x0000000140077F70

extern _RTL_SRWLOCK g_0000000141C334C8;   // 0x0000000141C334C8
extern char g_0000000141C334D0[];   // 0x0000000141C334D0
extern void* g_0000000141C334D8;   // 0x0000000141C334D8
extern unsigned long long g_0000000141C334E0;   // 0x0000000141C334E0
extern float g_0000000141C334E8;   // 0x0000000141C334E8
struct List_140C23DD0;
extern List_140C23DD0 g_0000000141C334F0;   // 0x0000000141C334F0
extern void* g_0000000141C334F8;   // 0x0000000141C334F8
extern void* g_0000000141C33500;   // 0x0000000141C33500
extern unsigned long long g_0000000141C33508;   // 0x0000000141C33508
extern unsigned long long g_0000000141C33510;   // 0x0000000141C33510
void sub_0000000141545DA0();   // 0x0000000141545DA0

// Builds the locked hash table (8 buckets, load factor 1.0, empty element list) and registers its destructor.
// 0x0000000140053680
int sub_0000000140053680()
{
    InitializeSRWLock(&g_0000000141C334C8);
    *reinterpret_cast<unsigned long long*>(g_0000000141C334D0) = 8;
    g_0000000141C334E0 = 0;
    g_0000000141C334D8 = 0;
    g_0000000141C334E8 = 1.0f;
    *reinterpret_cast<void**>(&g_0000000141C334F0) = &g_0000000141C334F0;
    g_0000000141C334F8 = &g_0000000141C334F0;
    g_0000000141C33500 = 0;
    g_0000000141C33508 = 0x300;
    g_0000000141C33510 = 0x40;
    sub_0000000140077F70(reinterpret_cast<Set_140077F70*>(g_0000000141C334D0), 0x340);
    return atexit(sub_0000000141545DA0);
}
