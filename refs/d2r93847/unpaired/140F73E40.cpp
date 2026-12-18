// Runs 0x140F70820 on the settings member at +0x26BE0, with the argument.

unsigned char* sub_0000000140E21140();   // 0x0000000140E21140
void sub_0000000140F70820(unsigned char* pMember, void* pArg);   // 0x0000000140F70820

// 0x0000000140F73E40
void sub_0000000140F73E40(void* pArg)
{
    unsigned char* pSettings = sub_0000000140E21140();
    sub_0000000140F70820(pSettings + 0x26BE0, pArg);
}
