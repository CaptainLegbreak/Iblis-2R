// Runs 0x1408CC7A0 on the global at 0x143444580, then 0x140078D20 on the global at 0x143444578 (a dynamic initializer or atexit
// destructor, written as a plain function).

void sub_00000001408CC7A0(void* pObject);   // 0x00000001408CC7A0
struct D2LogLockStrc;

void sub_0000000140078D20_DeleteLock(D2LogLockStrc* pLock);   // 0x0000000140078D20
extern char g_0000000143444580;   // 0x0000000143444580
extern D2LogLockStrc g_0000000143444578;   // 0x0000000143444578

// 0x0000000141C87FF0
void sub_0000000141C87FF0()
{
    sub_00000001408CC7A0(&g_0000000143444580);
    sub_0000000140078D20_DeleteLock(&g_0000000143444578);
}
