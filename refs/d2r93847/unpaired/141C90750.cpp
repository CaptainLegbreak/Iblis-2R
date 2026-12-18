// Runs 0x140EAA3F0 on the global at 0x143557C08, then 0x140078D20 on the global at 0x143557C00 (a dynamic initializer or atexit
// destructor, written as a plain function).

void sub_0000000140EAA3F0(void* pObject);   // 0x0000000140EAA3F0
struct D2LogLockStrc;

void sub_0000000140078D20_DeleteLock(D2LogLockStrc* pLock);   // 0x0000000140078D20
extern char g_0000000143557C08;   // 0x0000000143557C08
extern D2LogLockStrc g_0000000143557C00;   // 0x0000000143557C00

// 0x0000000141C90750
void sub_0000000141C90750()
{
    sub_0000000140EAA3F0(&g_0000000143557C08);
    sub_0000000140078D20_DeleteLock(&g_0000000143557C00);
}
