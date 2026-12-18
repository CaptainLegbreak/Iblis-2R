// D2Game player messages: forwards its arguments to 0x1404F3C70 with 2 inserted as the third.

int sub_00000001404F3C70(void* pArg0, void* pArg1, int nMode, void* pArg2, int nArg3);   // 0x00000001404F3C70

// 0x00000001404AC050
int sub_00000001404AC050(void* pArg0, void* pArg1, void* pArg2, int nArg3)
{
    return sub_00000001404F3C70(pArg0, pArg1, 2, pArg2, nArg3);
}
