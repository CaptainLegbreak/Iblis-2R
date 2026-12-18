// Dynamic initializer (stands for the compiler's ??__E symbol): initialises the lock 0x142811018 of the global object,
// sets its vtable slot 0x142810FF0 to 0x141D6D770 and registers the destructor 0x141C8E3E0 with atexit.

struct D2LogLockStrc;

bool sub_000000014122AD70_InitLock(D2LogLockStrc* pLock);   // 0x000000014122AD70
extern D2LogLockStrc g_0000000142811018;   // 0x0000000142811018
struct D2AllocatorVTable;
extern D2AllocatorVTable g_0000000141D6D770;   // 0x0000000141D6D770
extern void* g_0000000142810FF0;   // 0x0000000142810FF0
void sub_0000000141C8E3E0();   // 0x0000000141C8E3E0
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034

// 0x000000014004ED70
void sub_000000014004ED70()
{
    sub_000000014122AD70_InitLock(&g_0000000142811018);
    g_0000000142810FF0 = &g_0000000141D6D770;
    atexit(sub_0000000141C8E3E0);
}
