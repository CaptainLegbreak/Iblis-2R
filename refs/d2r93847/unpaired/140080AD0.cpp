// WinMain.cpp: deletes the lock 0x1409F6F20 returns, then runs 0x14122B440 with 1000000.

struct D2LogLockStrc;

D2LogLockStrc* sub_00000001409F6F20();   // 0x00000001409F6F20
void sub_0000000140078D20_DeleteLock(D2LogLockStrc* pLock);   // 0x0000000140078D20
void sub_000000014122B440(int nValue);   // 0x000000014122B440

// 0x0000000140080AD0
void sub_0000000140080AD0()
{
    sub_0000000140078D20_DeleteLock(sub_00000001409F6F20());
    sub_000000014122B440(1000000);
}
