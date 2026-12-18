// Runs 0x140F372A0 on the settings member at +0x26648, with the argument.

unsigned char* sub_0000000140E21140();   // 0x0000000140E21140
void sub_0000000140F372A0(unsigned char* pMember, void* pArg);   // 0x0000000140F372A0

// 0x0000000140F38900
void sub_0000000140F38900(void* pArg)
{
    unsigned char* pSettings = sub_0000000140E21140();
    sub_0000000140F372A0(pSettings + 0x26648, pArg);
}
