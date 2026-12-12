void sub_00000001402253F0(void* pArg, bool nArg);   // 0x00000001402253F0

// Forwards to 0x1402253F0 with a fixed second argument.
// 0x00000001402201A0
void sub_00000001402201A0(void* pArg)
{
    sub_00000001402253F0(pArg, false);
}
