// Forwards its four arguments to 0x140BC02C0 with nullptr as the fifth.

int sub_0000000140BC02C0(void* pArg0, void* pArg1, void* pArg2, void* pArg3, void* nArg4);   // 0x0000000140BC02C0

// 0x0000000140BC07B0
int sub_0000000140BC07B0(void* pArg0, void* pArg1, void* pArg2, void* pArg3)
{
    return sub_0000000140BC02C0(pArg0, pArg1, pArg2, pArg3, nullptr);
}
