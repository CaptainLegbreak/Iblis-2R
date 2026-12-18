// Forwards its four arguments to 0x140BBA3C0 with a null fifth.

int sub_0000000140BBA3C0(void* pArg0, void* pArg1, void* pArg2, void* pArg3, void* pArg4);   // 0x0000000140BBA3C0

// 0x0000000140BBAA80
int sub_0000000140BBAA80(void* pArg0, void* pArg1, void* pArg2, void* pArg3)
{
    return sub_0000000140BBA3C0(pArg0, pArg1, pArg2, pArg3, nullptr);
}
