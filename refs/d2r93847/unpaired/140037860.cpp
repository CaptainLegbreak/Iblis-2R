// A global lock's dynamic initializer, written as a plain function: initialises the lock at 0x142A4EA98 and
// registers its destructor (0x141C7E160) with atexit.

struct D2LogLockStrc;

bool sub_000000014122AD70_InitLock(D2LogLockStrc* pLock);   // 0x000000014122AD70
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034
void sub_0000000141C7E160();   // 0x0000000141C7E160
extern D2LogLockStrc g_0000000142A4EA98;   // 0x0000000142A4EA98

// 0x0000000140037860
void sub_0000000140037860()
{
    sub_000000014122AD70_InitLock(&g_0000000142A4EA98);
    atexit(sub_0000000141C7E160);
}
