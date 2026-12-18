// A global's dynamic initializer, written as a plain function: initialises the object at 0x1434FB318 and
// registers its destructor (0x141C8CBB0) with atexit.

struct D2LogLockStrc;

bool sub_000000014122AD70_InitLock(D2LogLockStrc* pLock);   // 0x000000014122AD70
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034
void sub_0000000141C8CBB0();   // 0x0000000141C8CBB0
extern D2LogLockStrc g_00000001434FB318;   // 0x00000001434FB318

// 0x000000014004D3F0
void sub_000000014004D3F0()
{
    sub_000000014122AD70_InitLock(&g_00000001434FB318);
    atexit(sub_0000000141C8CBB0);
}
