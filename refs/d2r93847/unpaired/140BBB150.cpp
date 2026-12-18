// Forwards its four arguments to 0x140BBAAB0 with a null fifth.

int sub_0000000140BBAAB0(void* pArg0, void* pArg1, void* pArg2, void* pArg3, void* pArg4);   // 0x0000000140BBAAB0

// 0x0000000140BBB150
int sub_0000000140BBB150(void* pArg0, void* pArg1, void* pArg2, void* pArg3)
{
    return sub_0000000140BBAAB0(pArg0, pArg1, pArg2, pArg3, nullptr);
}
