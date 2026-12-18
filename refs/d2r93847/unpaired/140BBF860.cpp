// Forwards its four arguments to 0x140BBF430 with nullptr as the fifth.

int sub_0000000140BBF430(void* pArg0, void* pArg1, void* pArg2, void* pArg3, void* nArg4);   // 0x0000000140BBF430

// 0x0000000140BBF860
int sub_0000000140BBF860(void* pArg0, void* pArg1, void* pArg2, void* pArg3)
{
    return sub_0000000140BBF430(pArg0, pArg1, pArg2, pArg3, nullptr);
}
