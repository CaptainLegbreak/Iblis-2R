// Runs 0x140F6D280 on the settings member at +0x26CF8, with the argument.

unsigned char* sub_0000000140E21140();   // 0x0000000140E21140
void sub_0000000140F6D280(unsigned char* pMember, void* pArg);   // 0x0000000140F6D280

// 0x0000000140F6DB50
void sub_0000000140F6DB50(void* pArg)
{
    unsigned char* pSettings = sub_0000000140E21140();
    sub_0000000140F6D280(pSettings + 0x26CF8, pArg);
}
