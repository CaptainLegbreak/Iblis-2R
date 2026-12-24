typedef void (*FreeFunc)();
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8

// Calls the function in the global pointer at 0x1418A86E8 with the caller's arguments.
// 0x0000000140AFC890
void sub_0000000140AFC890()
{
    gpfn_00000001418A86E8();
}
