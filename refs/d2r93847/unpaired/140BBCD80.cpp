// Forwards its four arguments to 0x140BBC950 with nullptr as the fifth.

int sub_0000000140BBC950(void* pArg0, void* pArg1, void* pArg2, void* pArg3, void* nArg4);   // 0x0000000140BBC950

// 0x0000000140BBCD80
int sub_0000000140BBCD80(void* pArg0, void* pArg1, void* pArg2, void* pArg3)
{
    return sub_0000000140BBC950(pArg0, pArg1, pArg2, pArg3, nullptr);
}
