// Runs 0x140EEECA0 on the settings member at +0x269B0, with the argument.

unsigned char* sub_0000000140E21140();   // 0x0000000140E21140
void sub_0000000140EEECA0(unsigned char* pMember, void* pArg);   // 0x0000000140EEECA0

// 0x0000000140EEF7A0
void sub_0000000140EEF7A0(void* pArg)
{
    unsigned char* pSettings = sub_0000000140E21140();
    sub_0000000140EEECA0(pSettings + 0x269B0, pArg);
}
