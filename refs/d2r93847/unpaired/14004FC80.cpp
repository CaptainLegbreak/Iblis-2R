// A global's dynamic initializer, written as a plain function: initialises the object at 0x143546470 and
// registers its destructor (0x141C8EC60) with atexit.

struct D2LogLockStrc;

bool sub_000000014122AD70_InitLock(D2LogLockStrc* pLock);   // 0x000000014122AD70
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034
void sub_0000000141C8EC60();   // 0x0000000141C8EC60
extern D2LogLockStrc g_0000000143546470;   // 0x0000000143546470

// 0x000000014004FC80
void sub_000000014004FC80()
{
    sub_000000014122AD70_InitLock(&g_0000000143546470);
    atexit(sub_0000000141C8EC60);
}
