// Runs 0x140078D20 on the global at 0x142A9AD28, then 0x14122FAA0 on the global at 0x142A9AC90 (a dynamic initializer or atexit
// destructor, written as a plain function).

struct D2LogLockStrc;

void sub_0000000140078D20_DeleteLock(D2LogLockStrc* pLock);   // 0x0000000140078D20
void sub_000000014122FAA0(void* pObject);   // 0x000000014122FAA0
extern D2LogLockStrc g_0000000142A9AD28;   // 0x0000000142A9AD28
extern char g_0000000142A9AC90;   // 0x0000000142A9AC90

// 0x0000000141C82660
void sub_0000000141C82660()
{
    sub_0000000140078D20_DeleteLock(&g_0000000142A9AD28);
    sub_000000014122FAA0(&g_0000000142A9AC90);
}
