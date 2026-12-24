extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

struct Set_140077F70;
void sub_0000000140077F70(Set_140077F70* pMap, unsigned long long nRequested);   // 0x0000000140077F70

extern _RTL_SRWLOCK g_0000000141C33448;   // 0x0000000141C33448
extern char g_0000000141C33450[];   // 0x0000000141C33450
extern void* g_0000000141C33458;   // 0x0000000141C33458
extern unsigned long long g_0000000141C33460;   // 0x0000000141C33460
extern float g_0000000141C33468;   // 0x0000000141C33468
struct List_140C23E40;
extern List_140C23E40 g_0000000141C33470;   // 0x0000000141C33470
extern void* g_0000000141C33478;   // 0x0000000141C33478
extern void* g_0000000141C33480;   // 0x0000000141C33480
extern unsigned long long g_0000000141C33488;   // 0x0000000141C33488
extern unsigned long long g_0000000141C33490;   // 0x0000000141C33490
void sub_0000000141545D80();   // 0x0000000141545D80

// Builds the locked hash table (8 buckets, load factor 1.0, empty element list) and registers its destructor.
// 0x00000001400535F0
int sub_00000001400535F0()
{
    InitializeSRWLock(&g_0000000141C33448);
    *reinterpret_cast<unsigned long long*>(g_0000000141C33450) = 8;
    g_0000000141C33460 = 0;
    g_0000000141C33458 = 0;
    g_0000000141C33468 = 1.0f;
    *reinterpret_cast<void**>(&g_0000000141C33470) = &g_0000000141C33470;
    g_0000000141C33478 = &g_0000000141C33470;
    g_0000000141C33480 = 0;
    g_0000000141C33488 = 0x400;
    g_0000000141C33490 = 0x200;
    sub_0000000140077F70(reinterpret_cast<Set_140077F70*>(g_0000000141C33450), 0x600);
    return atexit(sub_0000000141545D80);
}
