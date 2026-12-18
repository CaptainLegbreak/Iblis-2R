// Dynamic initializer (stands for the compiler's ??__E symbol): initialises the lock 0x142807D28 of the global object,
// sets its vtable slot 0x142807D00 to 0x141D6D770 and registers the destructor 0x141C8DBC0 with atexit.

struct D2LogLockStrc;

bool sub_000000014122AD70_InitLock(D2LogLockStrc* pLock);   // 0x000000014122AD70
extern D2LogLockStrc g_0000000142807D28;   // 0x0000000142807D28
struct D2AllocatorVTable;
extern D2AllocatorVTable g_0000000141D6D770;   // 0x0000000141D6D770
extern void* g_0000000142807D00;   // 0x0000000142807D00
void sub_0000000141C8DBC0();   // 0x0000000141C8DBC0
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034

// 0x000000014004E3B0
void sub_000000014004E3B0()
{
    sub_000000014122AD70_InitLock(&g_0000000142807D28);
    g_0000000142807D00 = &g_0000000141D6D770;
    atexit(sub_0000000141C8DBC0);
}
