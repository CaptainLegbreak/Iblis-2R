// Forwarder: calls 0x141001AF0 on the block at +0x11180 of the global 0x142800080 with the four arguments. Written
// from the disassembly.

extern void* g_0000000142800080;   // 0x0000000142800080
void sub_0000000141001AF0(void* pBlock, void* pFirst, void* pSecond, void* pThird, void* pFourth);   // 0x0000000141001AF0

// 0x0000000141002BD0
void sub_0000000141002BD0(void* pFirst, void* pSecond, void* pThird, void* pFourth)
{
    sub_0000000141001AF0(static_cast<char*>(g_0000000142800080) + 0x11180, pFirst, pSecond, pThird, pFourth);
}
