// A global's dynamic initializer, written as a plain function: initialises the object at 0x14343FED0 and
// registers its destructor (0x141C86170) with atexit.

struct D2LogLockStrc;

bool sub_000000014122AD70_InitLock(D2LogLockStrc* pLock);   // 0x000000014122AD70
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034
void sub_0000000141C86170();   // 0x0000000141C86170
extern D2LogLockStrc g_000000014343FED0;   // 0x000000014343FED0

// 0x0000000140044100
void sub_0000000140044100()
{
    sub_000000014122AD70_InitLock(&g_000000014343FED0);
    atexit(sub_0000000141C86170);
}
