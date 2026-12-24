struct D2Row140DD8BE0Strc
{
    unsigned char aBytes[16];           // 0x00
};

// Copies a 16x16 byte block between two strided buffers.
// 0x0000000140DD8BE0
void sub_0000000140DD8BE0(const unsigned char* pSrc, int nSrcStride, unsigned char* pDst, int nDstStride)
{
    for (long long i = 16; i != 0; --i)
    {
        *(D2Row140DD8BE0Strc*)pDst = *(const D2Row140DD8BE0Strc*)pSrc;
        pSrc += nSrcStride;
        pDst += nDstStride;
    }
}
