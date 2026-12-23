typedef void (*D2Callback0000000141548C24)();
extern D2Callback0000000141548C24 DeleteCriticalSection;   // 0x00000001415DCA58
// iblis: differs only used here through its pointer-argument ABI

// Calls the function in the global pointer at 0x00000001415DCA58 with the caller's arguments.
// 0x0000000141548C24
void sub_0000000141548C24()
{
    DeleteCriticalSection();
}
