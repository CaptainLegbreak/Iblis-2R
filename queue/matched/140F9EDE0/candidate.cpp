// Fills the buffer with +infinity floats (bit pattern 0x7F800000): count * stride bytes, or 12 bytes when the count is 0, in 4-byte units.
struct Buf1410230B0
{
    void* pData;           // +0x00
    unsigned int nStride;  // +0x08
    unsigned int nCount;   // +0x0C
};

void sub_0000000140794420(unsigned int* pValues, unsigned int nValue, unsigned int nCount);   // 0x0000000140794420

// 0x0000000140F9EDE0
void sub_0000000140F9EDE0(Buf1410230B0* pBuf)
{
    unsigned int nBytes = pBuf->nCount ? pBuf->nCount * pBuf->nStride : 12;
    sub_0000000140794420((unsigned int*)pBuf->pData, 0x7f800000, nBytes >> 2);
}
