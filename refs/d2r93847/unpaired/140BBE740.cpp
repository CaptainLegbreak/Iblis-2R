// Forwards its four arguments to 0x140BBE310 with nullptr as the fifth.

int sub_0000000140BBE310(void* pArg0, void* pArg1, void* pArg2, void* pArg3, void* nArg4);   // 0x0000000140BBE310

// 0x0000000140BBE740
int sub_0000000140BBE740(void* pArg0, void* pArg1, void* pArg2, void* pArg3)
{
    return sub_0000000140BBE310(pArg0, pArg1, pArg2, pArg3, nullptr);
}
