// Runs 0x140078D20, then 0x14121AF70 (tail call), neither with an argument set up.

void sub_0000000140078D20_DeleteLock();   // 0x0000000140078D20
// iblis: differs called with no argument here (rcx is not set before the call), the verified callers pass a D2LogLockStrc*
void sub_000000014121AF70();   // 0x000000014121AF70

// 0x000000014120D620
void sub_000000014120D620()
{
    sub_0000000140078D20_DeleteLock();
    sub_000000014121AF70();
}
