void sub_000000014116F560(void* pArg, int nArg);   // 0x000000014116F560
// iblis: differs only used here through its pointer-argument ABI

// Forwards to 0x000000014116F560 with a fixed second argument.
// 0x000000014116E070
void sub_000000014116E070(void* pArg)
{
    sub_000000014116F560(pArg, 0);
}
