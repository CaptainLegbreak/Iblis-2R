typedef void (*D2Callback0000000141548C44)();
extern D2Callback0000000141548C44 LeaveCriticalSection;   // 0x00000001415DC818
// iblis: differs only used here through its pointer-argument ABI

// Calls the function in the global pointer at 0x00000001415DC818 with the caller's arguments.
// 0x0000000141548C44
void sub_0000000141548C44()
{
    LeaveCriticalSection();
}
