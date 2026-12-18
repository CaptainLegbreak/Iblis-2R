// Game.cpp: sends the new-game packet (0x140479290, true) with the argument, then packet 0x140477320 with 0.

void sub_0000000140479290(void* pClient, bool bValue, void* pArg);   // 0x0000000140479290
void sub_0000000140477320(void* pClient, int nValue);   // 0x0000000140477320

// 0x0000000140407130
void sub_0000000140407130(void* pClient, void* pArg)
{
    sub_0000000140479290(pClient, true, pArg);
    sub_0000000140477320(pClient, 0);
}
