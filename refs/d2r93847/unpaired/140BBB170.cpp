// Forwards its four arguments to 0x140BBAD20 with a null fifth.

int sub_0000000140BBAD20(void* pArg0, void* pArg1, void* pArg2, void* pArg3, void* pArg4);   // 0x0000000140BBAD20

// 0x0000000140BBB170
int sub_0000000140BBB170(void* pArg0, void* pArg1, void* pArg2, void* pArg3)
{
    return sub_0000000140BBAD20(pArg0, pArg1, pArg2, pArg3, nullptr);
}
