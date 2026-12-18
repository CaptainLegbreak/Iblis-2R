// Forwards its four arguments to 0x140BC0CF0 with nullptr as the fifth.

int sub_0000000140BC0CF0(void* pArg0, void* pArg1, void* pArg2, void* pArg3, void* nArg4);   // 0x0000000140BC0CF0

// 0x0000000140BC11D0
int sub_0000000140BC11D0(void* pArg0, void* pArg1, void* pArg2, void* pArg3)
{
    return sub_0000000140BC0CF0(pArg0, pArg1, pArg2, pArg3, nullptr);
}
