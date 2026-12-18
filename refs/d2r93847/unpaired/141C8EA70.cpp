// Runs 0x140078D20 on the global at 0x143546018, then 0x14122FAA0 on the global at 0x143545F80 (a dynamic initializer or atexit
// destructor, written as a plain function).

struct D2LogLockStrc;

void sub_0000000140078D20_DeleteLock(D2LogLockStrc* pLock);   // 0x0000000140078D20
void sub_000000014122FAA0(void* pObject);   // 0x000000014122FAA0
extern D2LogLockStrc g_0000000143546018;   // 0x0000000143546018
extern char g_0000000143545F80;   // 0x0000000143545F80

// 0x0000000141C8EA70
void sub_0000000141C8EA70()
{
    sub_0000000140078D20_DeleteLock(&g_0000000143546018);
    sub_000000014122FAA0(&g_0000000143545F80);
}
