// Forwarder: passes its arguments on to 0x1411116F0 with two null pointers inserted before the last one. Written
// from the disassembly.

void sub_00000001411116F0(void* pFirst, void* pSecond, void* pThird, void* pFourth, int nValue, void* pExtra1, void* pExtra2, void* pLast);   // 0x00000001411116F0

// 0x0000000141112800
void sub_0000000141112800(void* pFirst, void* pSecond, void* pThird, void* pFourth, int nValue, void* pLast)
{
    sub_00000001411116F0(pFirst, pSecond, pThird, pFourth, nValue, nullptr, nullptr, pLast);
}
