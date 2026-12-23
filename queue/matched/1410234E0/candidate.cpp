// Fills the buffer with +infinity floats (bit pattern 0x7F800000): count * stride bytes, or 16 bytes when the count is 0, in 4-byte units.
struct Buf1410234E0
{
    void* pData;           // +0x00
    unsigned int nStride;  // +0x08
    unsigned int nCount;   // +0x0C
};

void sub_0000000140805540(unsigned int* pValues, unsigned int nValue, unsigned int nCount);   // 0x0000000140805540

// 0x00000001410234E0
void sub_00000001410234E0(Buf1410234E0* pBuf)
{
    unsigned int nBytes = pBuf->nCount ? pBuf->nCount * pBuf->nStride : 16;
    sub_0000000140805540((unsigned int*)pBuf->pData, 0x7f800000, nBytes >> 2);
}
