// A global's dynamic initializer, written as a plain function: initialises the object at 0x142A8AF20 and
// registers its destructor (0x141C7E580) with atexit.

struct D2LogLockStrc;

bool sub_000000014122AD70_InitLock(D2LogLockStrc* pLock);   // 0x000000014122AD70
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034
void sub_0000000141C7E580();   // 0x0000000141C7E580
extern D2LogLockStrc g_0000000142A8AF20;   // 0x0000000142A8AF20

// 0x0000000140037BC0
void sub_0000000140037BC0()
{
    sub_000000014122AD70_InitLock(&g_0000000142A8AF20);
    atexit(sub_0000000141C7E580);
}
