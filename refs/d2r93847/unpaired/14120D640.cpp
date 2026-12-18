// Runs 0x14121AEF0, then 0x140078D20 (tail call), neither with an argument set up.

void sub_000000014121AEF0();   // 0x000000014121AEF0
void sub_0000000140078D20_DeleteLock();   // 0x0000000140078D20
// iblis: differs called with no argument here (rcx is not set before the call), the verified callers pass a D2LogLockStrc*

// 0x000000014120D640
void sub_000000014120D640()
{
    sub_000000014121AEF0();
    sub_0000000140078D20_DeleteLock();
}
