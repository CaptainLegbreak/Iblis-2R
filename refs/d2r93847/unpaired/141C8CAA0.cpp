// Runs 0x140078D20 on the global at 0x1434FB3D8, then 0x14122FAA0 on the global at 0x1434FB340 (a dynamic initializer or atexit
// destructor, written as a plain function).

struct D2LogLockStrc;

void sub_0000000140078D20_DeleteLock(D2LogLockStrc* pLock);   // 0x0000000140078D20
void sub_000000014122FAA0(void* pObject);   // 0x000000014122FAA0
extern D2LogLockStrc g_00000001434FB3D8;   // 0x00000001434FB3D8
extern char g_00000001434FB340;   // 0x00000001434FB340

// 0x0000000141C8CAA0
void sub_0000000141C8CAA0()
{
    sub_0000000140078D20_DeleteLock(&g_00000001434FB3D8);
    sub_000000014122FAA0(&g_00000001434FB340);
}
