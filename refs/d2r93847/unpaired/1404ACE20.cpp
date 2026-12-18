// D2Game player messages: forwards its arguments to 0x1404F3B80 with 2 inserted as the third.

int sub_00000001404F3B80(void* pArg0, void* pArg1, int nMode, void* pArg2, int nArg3);   // 0x00000001404F3B80

// 0x00000001404ACE20
int sub_00000001404ACE20(void* pArg0, void* pArg1, void* pArg2, int nArg3)
{
    return sub_00000001404F3B80(pArg0, pArg1, 2, pArg2, nArg3);
}
