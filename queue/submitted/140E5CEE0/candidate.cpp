// 0x0000000140E5CEE0
void sub_0000000140E5CEE0(const unsigned char* pSrc, int nSrcStride, unsigned char* pDst, int nDstStride)
{
    for (int i = 0; i < 8; ++i)
    {
        *(unsigned long long*)pDst = *(const unsigned long long*)pSrc;
        pSrc += nSrcStride;
        pDst += nDstStride;
    }
}
