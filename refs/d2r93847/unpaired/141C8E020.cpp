// Runs 0x140078D20 on the global at 0x143543928, then 0x14122FAA0 on the global at 0x143543890 (a dynamic initializer or atexit
// destructor, written as a plain function).

struct D2LogLockStrc;

void sub_0000000140078D20_DeleteLock(D2LogLockStrc* pLock);   // 0x0000000140078D20
void sub_000000014122FAA0(void* pObject);   // 0x000000014122FAA0
extern D2LogLockStrc g_0000000143543928;   // 0x0000000143543928
extern char g_0000000143543890;   // 0x0000000143543890

// 0x0000000141C8E020
void sub_0000000141C8E020()
{
    sub_0000000140078D20_DeleteLock(&g_0000000143543928);
    sub_000000014122FAA0(&g_0000000143543890);
}
