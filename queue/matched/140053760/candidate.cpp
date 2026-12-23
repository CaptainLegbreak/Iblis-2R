extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

struct Set_140086D30;
void sub_0000000140086D30(Set_140086D30* pMap, unsigned long long nRequested);   // 0x0000000140086D30

extern _RTL_SRWLOCK g_0000000141D22698;   // 0x0000000141D22698
extern char g_0000000141D226A0[];   // 0x0000000141D226A0
extern void* g_0000000141D226A8;   // 0x0000000141D226A8
extern unsigned long long g_0000000141D226B0;   // 0x0000000141D226B0
extern float g_0000000141D226B8;   // 0x0000000141D226B8
struct List_140C9F8A0;
extern List_140C9F8A0 g_0000000141D226C0;   // 0x0000000141D226C0
extern void* g_0000000141D226C8;   // 0x0000000141D226C8
extern void* g_0000000141D226D0;   // 0x0000000141D226D0
extern unsigned long long g_0000000141D226D8;   // 0x0000000141D226D8
extern unsigned long long g_0000000141D226E0;   // 0x0000000141D226E0
void sub_00000001415D4590();   // 0x00000001415D4590

// Builds the locked hash table (8 buckets, load factor 1.0, empty element list) and registers its destructor.
// 0x0000000140053760
int sub_0000000140053760()
{
    InitializeSRWLock(&g_0000000141D22698);
    *reinterpret_cast<unsigned long long*>(g_0000000141D226A0) = 8;
    g_0000000141D226B0 = 0;
    g_0000000141D226A8 = 0;
    g_0000000141D226B8 = 1.0f;
    *reinterpret_cast<void**>(&g_0000000141D226C0) = &g_0000000141D226C0;
    g_0000000141D226C8 = &g_0000000141D226C0;
    g_0000000141D226D0 = 0;
    g_0000000141D226D8 = 0x300;
    g_0000000141D226E0 = 0x40;
    sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(g_0000000141D226A0), 0x340);
    return atexit(sub_00000001415D4590);
}
