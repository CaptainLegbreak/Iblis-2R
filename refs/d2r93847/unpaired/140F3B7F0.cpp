// Runs 0x140F3AC30 on the settings member at +0x26898, with the argument.

unsigned char* sub_0000000140E21140();   // 0x0000000140E21140
void sub_0000000140F3AC30(unsigned char* pMember, void* pArg);   // 0x0000000140F3AC30

// 0x0000000140F3B7F0
void sub_0000000140F3B7F0(void* pArg)
{
    unsigned char* pSettings = sub_0000000140E21140();
    sub_0000000140F3AC30(pSettings + 0x26898, pArg);
}
