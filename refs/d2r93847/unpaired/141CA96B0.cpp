// Runs 0x140078D20 on the global at 0x143BB5788, then 0x14122FAA0 on the global at 0x143BB56F0 (a dynamic initializer or atexit
// destructor, written as a plain function).

struct D2LogLockStrc;

void sub_0000000140078D20_DeleteLock(D2LogLockStrc* pLock);   // 0x0000000140078D20
void sub_000000014122FAA0(void* pObject);   // 0x000000014122FAA0
extern D2LogLockStrc g_0000000143BB5788;   // 0x0000000143BB5788
extern char g_0000000143BB56F0;   // 0x0000000143BB56F0

// 0x0000000141CA96B0
void sub_0000000141CA96B0()
{
    sub_0000000140078D20_DeleteLock(&g_0000000143BB5788);
    sub_000000014122FAA0(&g_0000000143BB56F0);
}
