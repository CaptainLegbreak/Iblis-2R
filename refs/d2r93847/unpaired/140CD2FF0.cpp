// Forwarder: calls 0x140CD3750 with kind 8 / mode 4, two null pointers and the remaining arguments. Written from the
// disassembly.

void sub_0000000140CD3750(void* pFirst, int nKind, void* pSecond, int nMode, void* pExtra1, void* pExtra2, void* pThird, int nFourth);   // 0x0000000140CD3750

// 0x0000000140CD2FF0
void sub_0000000140CD2FF0(void* pFirst, void* pSecond, void* pThird, int nFourth)
{
    sub_0000000140CD3750(pFirst, 8, pSecond, 4, nullptr, nullptr, pThird, nFourth);
}
