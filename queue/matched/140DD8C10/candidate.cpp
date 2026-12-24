// 0x0000000140DD8C10
void sub_0000000140DD8C10(const unsigned char* pSrc, int nSrcStride, unsigned char* pDst, int nDstStride)
{
    for (int i = 0; i < 8; ++i)
    {
        *(unsigned long long*)pDst = *(const unsigned long long*)pSrc;
        pSrc += nSrcStride;
        pDst += nDstStride;
    }
}
