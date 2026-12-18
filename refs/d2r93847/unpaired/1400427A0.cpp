// A global's dynamic initializer, written as a plain function: initialises the object at 0x14341D278 and
// registers its destructor (0x141C850C0) with atexit.

struct D2LogLockStrc;

bool sub_000000014122AD70_InitLock(D2LogLockStrc* pLock);   // 0x000000014122AD70
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034
void sub_0000000141C850C0();   // 0x0000000141C850C0
extern D2LogLockStrc g_000000014341D278;   // 0x000000014341D278

// 0x00000001400427A0
void sub_00000001400427A0()
{
    sub_000000014122AD70_InitLock(&g_000000014341D278);
    atexit(sub_0000000141C850C0);
}
