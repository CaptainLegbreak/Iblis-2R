// Shuts the subsystem down once: when the flag 0x1434C1DE8 is set, runs 0x140A21010 and 0x140A216E0, clears the
// flag and deletes the lock 0x1434C1DF0.

struct D2LogLockStrc;

extern int g_00000001434C1DE8;   // 0x00000001434C1DE8
extern D2LogLockStrc g_00000001434C1DF0;   // 0x00000001434C1DF0
void sub_0000000140A21010();   // 0x0000000140A21010
void sub_0000000140A216E0();   // 0x0000000140A216E0
void sub_0000000140078D20_DeleteLock(D2LogLockStrc* pLock);   // 0x0000000140078D20

// 0x00000001409E8020
void sub_00000001409E8020()
{
    if (g_00000001434C1DE8)
    {
        sub_0000000140A21010();
        sub_0000000140A216E0();
        g_00000001434C1DE8 = 0;
        sub_0000000140078D20_DeleteLock(&g_00000001434C1DF0);
    }
}
