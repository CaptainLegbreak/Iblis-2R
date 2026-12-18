// Forwards its four arguments to 0x140BBD1E0 with nullptr as the fifth.

int sub_0000000140BBD1E0(void* pArg0, void* pArg1, void* pArg2, void* pArg3, void* nArg4);   // 0x0000000140BBD1E0

// 0x0000000140BBD620
int sub_0000000140BBD620(void* pArg0, void* pArg1, void* pArg2, void* pArg3)
{
    return sub_0000000140BBD1E0(pArg0, pArg1, pArg2, pArg3, nullptr);
}
