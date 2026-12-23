extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

struct Set_140086D30;
void sub_0000000140086D30(Set_140086D30* pMap, unsigned long long nRequested);   // 0x0000000140086D30

extern _RTL_SRWLOCK g_0000000141D22618;   // 0x0000000141D22618
extern char g_0000000141D22620[];   // 0x0000000141D22620
extern void* g_0000000141D22628;   // 0x0000000141D22628
extern unsigned long long g_0000000141D22630;   // 0x0000000141D22630
extern float g_0000000141D22638;   // 0x0000000141D22638
struct List_140C9F910;
extern List_140C9F910 g_0000000141D22640;   // 0x0000000141D22640
extern void* g_0000000141D22648;   // 0x0000000141D22648
extern void* g_0000000141D22650;   // 0x0000000141D22650
extern unsigned long long g_0000000141D22658;   // 0x0000000141D22658
extern unsigned long long g_0000000141D22660;   // 0x0000000141D22660
void sub_00000001415D4570();   // 0x00000001415D4570

// Builds the locked hash table (8 buckets, load factor 1.0, empty element list) and registers its destructor.
// 0x00000001400536D0
int sub_00000001400536D0()
{
    InitializeSRWLock(&g_0000000141D22618);
    *reinterpret_cast<unsigned long long*>(g_0000000141D22620) = 8;
    g_0000000141D22630 = 0;
    g_0000000141D22628 = 0;
    g_0000000141D22638 = 1.0f;
    *reinterpret_cast<void**>(&g_0000000141D22640) = &g_0000000141D22640;
    g_0000000141D22648 = &g_0000000141D22640;
    g_0000000141D22650 = 0;
    g_0000000141D22658 = 0x400;
    g_0000000141D22660 = 0x200;
    sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(g_0000000141D22620), 0x600);
    return atexit(sub_00000001415D4570);
}
