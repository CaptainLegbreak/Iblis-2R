// Runs 0x1409F6930 on the global at 0x1434C3FE0, then 0x140078D20 on the global at 0x1434C3FD8 (a dynamic initializer or atexit
// destructor, written as a plain function).

void sub_00000001409F6930(void* pObject);   // 0x00000001409F6930
struct D2LogLockStrc;

void sub_0000000140078D20_DeleteLock(D2LogLockStrc* pLock);   // 0x0000000140078D20
extern char g_00000001434C3FE0;   // 0x00000001434C3FE0
extern D2LogLockStrc g_00000001434C3FD8;   // 0x00000001434C3FD8

// 0x0000000141C898E0
void sub_0000000141C898E0()
{
    sub_00000001409F6930(&g_00000001434C3FE0);
    sub_0000000140078D20_DeleteLock(&g_00000001434C3FD8);
}
