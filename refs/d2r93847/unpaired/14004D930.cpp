// A global's dynamic initializer, written as a plain function: initialises the object at 0x14353E028 and
// registers its destructor (0x141C8D150) with atexit.

struct D2LogLockStrc;

bool sub_000000014122AD70_InitLock(D2LogLockStrc* pLock);   // 0x000000014122AD70
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034
void sub_0000000141C8D150();   // 0x0000000141C8D150
extern D2LogLockStrc g_000000014353E028;   // 0x000000014353E028

// 0x000000014004D930
void sub_000000014004D930()
{
    sub_000000014122AD70_InitLock(&g_000000014353E028);
    atexit(sub_0000000141C8D150);
}
