// Runs 0x140F628D0 on the settings member at +0x26AC8, with the argument.

unsigned char* sub_0000000140E21140();   // 0x0000000140E21140
void sub_0000000140F628D0(unsigned char* pMember, void* pArg);   // 0x0000000140F628D0

// 0x0000000140F66EB0
void sub_0000000140F66EB0(void* pArg)
{
    unsigned char* pSettings = sub_0000000140E21140();
    sub_0000000140F628D0(pSettings + 0x26AC8, pArg);
}
