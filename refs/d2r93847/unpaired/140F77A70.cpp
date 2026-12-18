// Runs 0x140F77420 on the settings member at +0x26780, with the argument.

unsigned char* sub_0000000140E21140();   // 0x0000000140E21140
void sub_0000000140F77420(unsigned char* pMember, void* pArg);   // 0x0000000140F77420

// 0x0000000140F77A70
void sub_0000000140F77A70(void* pArg)
{
    unsigned char* pSettings = sub_0000000140E21140();
    sub_0000000140F77420(pSettings + 0x26780, pArg);
}
