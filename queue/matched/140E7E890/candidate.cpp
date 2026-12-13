void sub_0000000140E7E4A0(void* pTarget, int nCount, void* pA, void* pB, void* pC);   // 0x0000000140E7E4A0

// Runs the helper on the first half of the buffer and then on the second half, which starts nCount qwords in.
// 0x0000000140E7E890
void sub_0000000140E7E890(unsigned long long* pBuffer, int nCount, void* pA0, void* pB0, void* pC0, void* pA1, void* pB1, void* pC1)
{
    sub_0000000140E7E4A0(pBuffer, nCount, pA0, pB0, pC0);
    sub_0000000140E7E4A0((char*)pBuffer + nCount * 8, nCount, pA1, pB1, pC1);
}
