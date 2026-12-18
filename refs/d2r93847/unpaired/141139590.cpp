// Forwards its arguments to 0x141139020 with false inserted as the fourth.

int sub_0000000141139020(void* pArg0, void* pArg1, void* pArg2, bool bFlag, void* pArg3);   // 0x0000000141139020

// 0x0000000141139590
int sub_0000000141139590(void* pArg0, void* pArg1, void* pArg2, void* pArg3)
{
    return sub_0000000141139020(pArg0, pArg1, pArg2, false, pArg3);
}
