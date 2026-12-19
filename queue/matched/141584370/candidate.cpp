void common_atof_l(void* pArg, int nArg);   // 0x000000014158393C
// iblis: differs only used here through its pointer-argument ABI

// Forwards to 0x000000014158393C with a fixed second argument.
// 0x0000000141584370
void sub_0000000141584370(void* pArg)
{
    common_atof_l(pArg, 0);
}
