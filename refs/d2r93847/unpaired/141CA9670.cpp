// Runs 0x140078D20 on the global at 0x143BB58C8, then 0x14122FAA0 on the global at 0x143BB5830 (a dynamic initializer or atexit
// destructor, written as a plain function).

struct D2LogLockStrc;

void sub_0000000140078D20_DeleteLock(D2LogLockStrc* pLock);   // 0x0000000140078D20
void sub_000000014122FAA0(void* pObject);   // 0x000000014122FAA0
extern D2LogLockStrc g_0000000143BB58C8;   // 0x0000000143BB58C8
extern char g_0000000143BB5830;   // 0x0000000143BB5830

// 0x0000000141CA9670
void sub_0000000141CA9670()
{
    sub_0000000140078D20_DeleteLock(&g_0000000143BB58C8);
    sub_000000014122FAA0(&g_0000000143BB5830);
}
