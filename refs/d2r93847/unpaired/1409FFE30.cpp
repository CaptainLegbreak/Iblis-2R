// Runs 0x141154550, then 0x140078D20 (tail call), neither with an argument set up.

void sub_0000000141154550();   // 0x0000000141154550
void sub_0000000140078D20_DeleteLock();   // 0x0000000140078D20
// iblis: differs called with no argument here (rcx is not set before the tail jump), the verified callers pass a D2LogLockStrc*

// 0x00000001409FFE30
void sub_00000001409FFE30()
{
    sub_0000000141154550();
    sub_0000000140078D20_DeleteLock();
}
