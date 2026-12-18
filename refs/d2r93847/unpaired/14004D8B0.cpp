// Dynamic initializer (stands for the compiler's ??__E symbol): initialises the lock 0x1427FF0C0 of the global object,
// sets its vtable slot 0x1427FF098 to 0x141D6D770 and registers the destructor 0x141C8D090 with atexit.

struct D2LogLockStrc;

bool sub_000000014122AD70_InitLock(D2LogLockStrc* pLock);   // 0x000000014122AD70
extern D2LogLockStrc g_00000001427FF0C0;   // 0x00000001427FF0C0
struct D2AllocatorVTable;
extern D2AllocatorVTable g_0000000141D6D770;   // 0x0000000141D6D770
extern void* g_00000001427FF098;   // 0x00000001427FF098
void sub_0000000141C8D090();   // 0x0000000141C8D090
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034

// 0x000000014004D8B0
void sub_000000014004D8B0()
{
    sub_000000014122AD70_InitLock(&g_00000001427FF0C0);
    g_00000001427FF098 = &g_0000000141D6D770;
    atexit(sub_0000000141C8D090);
}
