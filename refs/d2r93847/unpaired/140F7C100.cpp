// Runs 0x140F7AD10 on the settings member at +0x11618, with the argument.

unsigned char* sub_0000000140E21140();   // 0x0000000140E21140
void sub_0000000140F7AD10(unsigned char* pMember, void* pArg);   // 0x0000000140F7AD10

// 0x0000000140F7C100
void sub_0000000140F7C100(void* pArg)
{
    unsigned char* pSettings = sub_0000000140E21140();
    sub_0000000140F7AD10(pSettings + 0x11618, pArg);
}
