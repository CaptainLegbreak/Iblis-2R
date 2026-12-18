// Dynamic initializer (stands for the compiler's ??__E symbol): initialises the lock 0x1427D7870 of the global
// allocator 0x1427D7848, sets its vtable to 0x141D6D770 and registers the destructor 0x141C89E90 with atexit.

struct D2LogLockStrc;
struct D2AllocatorVTable;

struct D2AllocatorStrc
{
    const D2AllocatorVTable* pVTable;                // +0x00
};

bool sub_000000014122AD70_InitLock(D2LogLockStrc* pLock);   // 0x000000014122AD70
extern D2LogLockStrc g_00000001427D7870;   // 0x00000001427D7870
extern D2AllocatorVTable g_0000000141D6D770;   // 0x0000000141D6D770
extern D2AllocatorStrc g_00000001427D7848;   // 0x00000001427D7848
void sub_0000000141C89E90();   // 0x0000000141C89E90
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034

// 0x000000014004A560
void sub_000000014004A560()
{
    sub_000000014122AD70_InitLock(&g_00000001427D7870);
    g_00000001427D7848.pVTable = &g_0000000141D6D770;
    atexit(sub_0000000141C89E90);
}
