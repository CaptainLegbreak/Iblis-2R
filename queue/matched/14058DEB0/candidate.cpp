void sub_000000014058DDD0(void* pThis, int nKind, unsigned char nA, unsigned char nB);   // 0x000000014058DDD0

// 0x000000014058DEB0
void sub_000000014058DEB0(void* pThis, const unsigned char* pBytes)
{
    sub_000000014058DDD0(pThis, 1, pBytes[0], pBytes[1]);
}
