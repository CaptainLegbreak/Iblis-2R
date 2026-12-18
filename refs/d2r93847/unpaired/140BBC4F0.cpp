// Forwards its four arguments to 0x140BBC0C0 with nullptr as the fifth.

int sub_0000000140BBC0C0(void* pArg0, void* pArg1, void* pArg2, void* pArg3, void* nArg4);   // 0x0000000140BBC0C0

// 0x0000000140BBC4F0
int sub_0000000140BBC4F0(void* pArg0, void* pArg1, void* pArg2, void* pArg3)
{
    return sub_0000000140BBC0C0(pArg0, pArg1, pArg2, pArg3, nullptr);
}
