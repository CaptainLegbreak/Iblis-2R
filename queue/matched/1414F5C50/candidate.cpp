void common_atof_l(void* pArg, int nArg);   // 0x00000001414F521C
// iblis: differs only used here through its pointer-argument ABI

// Forwards to 0x00000001414F521C with a fixed second argument.
// 0x00000001414F5C50
void sub_00000001414F5C50(void* pArg)
{
    common_atof_l(pArg, 0);
}
