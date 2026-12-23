typedef void (*PFN_sub_00000001407CA900)();
extern PFN_sub_00000001407CA900 DeleteCriticalSection;   // 0x00000001415DCA58
// iblis: differs only used here through its pointer-argument ABI

// Calls the function in the global pointer at 0x00000001415DCA58 with the caller's arguments.
// 0x0000000141548C24
void sub_0000000141548C24()
{
    DeleteCriticalSection();
}
