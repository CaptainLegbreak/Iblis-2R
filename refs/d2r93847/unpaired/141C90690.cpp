// Runs 0x140EAA3F0 on the global at 0x143557BA8, then 0x140078D20 on the global at 0x143557BA0 (a dynamic initializer or atexit
// destructor, written as a plain function).

void sub_0000000140EAA3F0(void* pObject);   // 0x0000000140EAA3F0
struct D2LogLockStrc;

void sub_0000000140078D20_DeleteLock(D2LogLockStrc* pLock);   // 0x0000000140078D20
extern char g_0000000143557BA8;   // 0x0000000143557BA8
extern D2LogLockStrc g_0000000143557BA0;   // 0x0000000143557BA0

// 0x0000000141C90690
void sub_0000000141C90690()
{
    sub_0000000140EAA3F0(&g_0000000143557BA8);
    sub_0000000140078D20_DeleteLock(&g_0000000143557BA0);
}
