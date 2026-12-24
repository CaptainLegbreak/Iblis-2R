void mtx_do_lock(void* pArg, int nArg);   // 0x00000001414B9E4C
// iblis: differs only used here through its pointer-argument ABI

// Forwards to 0x00000001414B9E4C with a fixed second argument.
// 0x00000001414BA04C
void sub_00000001414BA04C(void* pArg)
{
    mtx_do_lock(pArg, 0);
}
