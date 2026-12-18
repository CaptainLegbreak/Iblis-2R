// Runs 0x140078D20 on the global at 0x142AAF588, then 0x14122FAA0 on the global at 0x142AAF4F0 (a dynamic initializer or atexit
// destructor, written as a plain function).

struct D2LogLockStrc;

void sub_0000000140078D20_DeleteLock(D2LogLockStrc* pLock);   // 0x0000000140078D20
void sub_000000014122FAA0(void* pObject);   // 0x000000014122FAA0
extern D2LogLockStrc g_0000000142AAF588;   // 0x0000000142AAF588
extern char g_0000000142AAF4F0;   // 0x0000000142AAF4F0

// 0x0000000141C83000
void sub_0000000141C83000()
{
    sub_0000000140078D20_DeleteLock(&g_0000000142AAF588);
    sub_000000014122FAA0(&g_0000000142AAF4F0);
}
