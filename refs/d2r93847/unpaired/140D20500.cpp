// Forwards to 0x140D20170 with the callback 0x140D20530 in front of the arguments.

void sub_0000000140D20530();   // 0x0000000140D20530
void* sub_0000000140D20170(void (*pfCallback)(), void* pArg1, void* pArg2, int nArg3, unsigned char nArg4);   // 0x0000000140D20170

// 0x0000000140D20500
void* sub_0000000140D20500(void* pArg1, void* pArg2, int nArg3, unsigned char nArg4)
{
    return sub_0000000140D20170(sub_0000000140D20530, pArg1, pArg2, nArg3, nArg4);
}
