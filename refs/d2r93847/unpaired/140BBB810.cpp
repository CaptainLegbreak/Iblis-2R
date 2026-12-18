// Forwards its four arguments to 0x140BBB190 with nullptr as the fifth.

int sub_0000000140BBB190(void* pArg0, void* pArg1, void* pArg2, void* pArg3, void* nArg4);   // 0x0000000140BBB190

// 0x0000000140BBB810
int sub_0000000140BBB810(void* pArg0, void* pArg1, void* pArg2, void* pArg3)
{
    return sub_0000000140BBB190(pArg0, pArg1, pArg2, pArg3, nullptr);
}
