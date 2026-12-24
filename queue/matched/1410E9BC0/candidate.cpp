void sub_00000001410EB0B0(void* pArg, int nArg);   // 0x00000001410EB0B0
// iblis: differs only used here through its pointer-argument ABI

// Forwards to 0x00000001410EB0B0 with a fixed second argument.
// 0x00000001410E9BC0
void sub_00000001410E9BC0(void* pArg)
{
    sub_00000001410EB0B0(pArg, 0);
}
