// D2Game skills : forwards its four arguments to 0x1404395E0 with 0x83 as the fifth.

int sub_00000001404395E0(void* pArg0, void* pArg1, void* pArg2, void* pArg3, int nArg4);   // 0x00000001404395E0

// 0x0000000140436FC0
int sub_0000000140436FC0(void* pArg0, void* pArg1, void* pArg2, void* pArg3)
{
    return sub_00000001404395E0(pArg0, pArg1, pArg2, pArg3, 0x83);
}
