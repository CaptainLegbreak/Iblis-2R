void sub_00000001405FCC10(void* pThis, int nKind, unsigned char nA, unsigned char nB);   // 0x00000001405FCC10

// 0x00000001405FCD10
void sub_00000001405FCD10(void* pThis, const unsigned char* pBytes)
{
    sub_00000001405FCC10(pThis, 3, pBytes[0], pBytes[1]);
}
