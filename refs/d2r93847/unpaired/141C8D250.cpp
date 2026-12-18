// Runs 0x140EAA3F0 on the global at 0x143542400, then 0x140078D20 on the global at 0x1435423F8 (a dynamic initializer or atexit
// destructor, written as a plain function).

void sub_0000000140EAA3F0(void* pObject);   // 0x0000000140EAA3F0
struct D2LogLockStrc;

void sub_0000000140078D20_DeleteLock(D2LogLockStrc* pLock);   // 0x0000000140078D20
extern char g_0000000143542400;   // 0x0000000143542400
extern D2LogLockStrc g_00000001435423F8;   // 0x00000001435423F8

// 0x0000000141C8D250
void sub_0000000141C8D250()
{
    sub_0000000140EAA3F0(&g_0000000143542400);
    sub_0000000140078D20_DeleteLock(&g_00000001435423F8);
}
