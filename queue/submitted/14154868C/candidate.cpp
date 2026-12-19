void mtx_do_lock(void* pArg, int nArg);   // 0x000000014154848C
// iblis: differs only used here through its pointer-argument ABI

// Forwards to 0x000000014154848C with a fixed second argument.
// 0x000000014154868C
void sub_000000014154868C(void* pArg)
{
    mtx_do_lock(pArg, 0);
}
