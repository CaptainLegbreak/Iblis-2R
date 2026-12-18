// Sends packet 0x9C/0x9D through 0x140479EA0 with action 8 (SCmd.cpp).

void sub_0000000140479EA0(void* pClient, void* pItem, void* pArg, unsigned char nAction, int nValue, int nUnknown);   // 0x0000000140479EA0

// 0x000000014047E920
void sub_000000014047E920(void* pClient, void* pItem, void* pArg, int nValue)
{
    sub_0000000140479EA0(pClient, pItem, pArg, 8, nValue, 0);
}
