extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

struct U64HashTable_1400DD330;
void sub_00000001400DD330(U64HashTable_1400DD330* pMap, unsigned long long nRequested);   // 0x00000001400DD330

extern _RTL_SRWLOCK g_0000000141997338;   // 0x0000000141997338
extern unsigned long long g_0000000141997340;   // 0x0000000141997340
struct Node_1405DF620;
extern Node_1405DF620** g_0000000141997348;   // 0x0000000141997348
extern unsigned long long g_0000000141997350;   // 0x0000000141997350
extern float g_0000000141997358;   // 0x0000000141997358
struct List_1405DF770;
extern List_1405DF770 g_0000000141997360;   // 0x0000000141997360
extern void* g_0000000141997368;   // 0x0000000141997368
extern void* g_0000000141997370;   // 0x0000000141997370
extern unsigned long long g_0000000141997378;   // 0x0000000141997378
extern unsigned long long g_0000000141997380;   // 0x0000000141997380
void sub_0000000141527A90();   // 0x0000000141527A90

// Builds the locked hash table (8 buckets, load factor 1.0, empty element list) and registers its destructor.
// 0x00000001400384F0
int sub_00000001400384F0()
{
    InitializeSRWLock(&g_0000000141997338);
    *reinterpret_cast<unsigned long long*>((char*)&g_0000000141997340) = 8;
    g_0000000141997350 = 0;
    g_0000000141997348 = (Node_1405DF620**)0;
    g_0000000141997358 = 1.0f;
    *reinterpret_cast<void**>((char*)&g_0000000141997360) = (char*)&g_0000000141997360;
    g_0000000141997368 = (char*)&g_0000000141997360;
    g_0000000141997370 = 0;
    g_0000000141997378 = 0x100;
    g_0000000141997380 = 0x80;
    sub_00000001400DD330(reinterpret_cast<U64HashTable_1400DD330*>((char*)&g_0000000141997340), 0x180);
    return atexit(sub_0000000141527A90);
}
