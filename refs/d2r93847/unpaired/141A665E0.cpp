// Forwards its arguments to 0x141A65EC0 with 3 inserted as the fourth.

int sub_0000000141A65EC0(void* pArg0, void* pArg1, void* pArg2, unsigned char nMode, void* pArg3);   // 0x0000000141A65EC0

// 0x0000000141A665E0
int sub_0000000141A665E0(void* pArg0, void* pArg1, void* pArg2, void* pArg3)
{
    return sub_0000000141A65EC0(pArg0, pArg1, pArg2, 3, pArg3);
}
