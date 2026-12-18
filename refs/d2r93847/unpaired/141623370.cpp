// Forwarder: passes its arguments on to 0x141623DD0 with a null pointer inserted before the last (float) one.
// Written from the disassembly.

void sub_0000000141623DD0(void* pFirst, void* pSecond, void* pThird, void* pFourth, int nValue, void* pExtra, float fValue);   // 0x0000000141623DD0

// 0x0000000141623370
void sub_0000000141623370(void* pFirst, void* pSecond, void* pThird, void* pFourth, int nValue, float fValue)
{
    sub_0000000141623DD0(pFirst, pSecond, pThird, pFourth, nValue, nullptr, fValue);
}
