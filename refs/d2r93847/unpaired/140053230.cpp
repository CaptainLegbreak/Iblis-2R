// A global's dynamic initializer, written as a plain function: initialises the object at 0x143559DA0 and
// registers its destructor (0x141C90FC0) with atexit.

struct D2LogLockStrc;

bool sub_000000014122AD70_InitLock(D2LogLockStrc* pLock);   // 0x000000014122AD70
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034
void sub_0000000141C90FC0();   // 0x0000000141C90FC0
extern D2LogLockStrc g_0000000143559DA0;   // 0x0000000143559DA0

// 0x0000000140053230
void sub_0000000140053230()
{
    sub_000000014122AD70_InitLock(&g_0000000143559DA0);
    atexit(sub_0000000141C90FC0);
}
