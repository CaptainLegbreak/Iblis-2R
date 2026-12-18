// A global's dynamic initializer, written as a plain function: initialises the object at 0x143559AC8 and
// registers its destructor (0x141C90F30) with atexit.

struct D2LogLockStrc;

bool sub_000000014122AD70_InitLock(D2LogLockStrc* pLock);   // 0x000000014122AD70
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034
void sub_0000000141C90F30();   // 0x0000000141C90F30
extern D2LogLockStrc g_0000000143559AC8;   // 0x0000000143559AC8

// 0x00000001400531F0
void sub_00000001400531F0()
{
    sub_000000014122AD70_InitLock(&g_0000000143559AC8);
    atexit(sub_0000000141C90F30);
}
