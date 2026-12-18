// Dynamic initializer (stands for the compiler's ??__E symbol): initialises the lock 0x14246B498 of the global object,
// sets its vtable slot 0x14246B470 to 0x141D6D770 and registers the destructor 0x141C86240 with atexit.

struct D2LogLockStrc;

bool sub_000000014122AD70_InitLock(D2LogLockStrc* pLock);   // 0x000000014122AD70
extern D2LogLockStrc g_000000014246B498;   // 0x000000014246B498
struct D2AllocatorVTable;
extern D2AllocatorVTable g_0000000141D6D770;   // 0x0000000141D6D770
extern void* g_000000014246B470;   // 0x000000014246B470
void sub_0000000141C86240();   // 0x0000000141C86240
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034

// 0x0000000140044150
void sub_0000000140044150()
{
    sub_000000014122AD70_InitLock(&g_000000014246B498);
    g_000000014246B470 = &g_0000000141D6D770;
    atexit(sub_0000000141C86240);
}
