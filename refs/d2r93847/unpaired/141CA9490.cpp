// Runs 0x141429120 on the global at 0x143B3D080, then 0x140078D20 on the global at 0x143B3D078 (a dynamic initializer or atexit
// destructor, written as a plain function).

void sub_0000000141429120(void* pObject);   // 0x0000000141429120
struct D2LogLockStrc;

void sub_0000000140078D20_DeleteLock(D2LogLockStrc* pLock);   // 0x0000000140078D20
extern char g_0000000143B3D080;   // 0x0000000143B3D080
extern D2LogLockStrc g_0000000143B3D078;   // 0x0000000143B3D078

// 0x0000000141CA9490
void sub_0000000141CA9490()
{
    sub_0000000141429120(&g_0000000143B3D080);
    sub_0000000140078D20_DeleteLock(&g_0000000143B3D078);
}
