typedef void (*PFN_sub_00000001415868F0)();
extern PFN_sub_00000001415868F0 g_00000001415DC898;   // 0x00000001415DC898
// iblis: differs only used here through its pointer-argument ABI

// Calls the function in the global pointer at 0x00000001415DC898 with the caller's arguments.
// 0x0000000141548C3C
void sub_0000000141548C3C()
{
    g_00000001415DC898();
}
