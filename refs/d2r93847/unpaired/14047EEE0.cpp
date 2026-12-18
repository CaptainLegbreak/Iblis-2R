// SCmd.cpp: sends through 0x140479CD0 with action 0x11.

void sub_0000000140479CD0(void* pClient, void* pArg, unsigned char nAction, void* pArg4, int nArg5);   // 0x0000000140479CD0

// 0x000000014047EEE0
void sub_000000014047EEE0(void* pClient, void* pUnused, void* pArg)
{
    sub_0000000140479CD0(pClient, pArg, 0x11, nullptr, 0);
}
