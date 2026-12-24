struct D2Buffer140F9E9B0Strc
{
    unsigned int* pData;                // 0x00
    unsigned int nStride;               // 0x08
    unsigned int nCount;                // 0x0C
};

void sub_0000000140794420(unsigned int* pData, unsigned int nValue, unsigned int nCount);   // 0x0000000140794420

// Fills the buffer with +infinity float bits.
// 0x0000000140F9E9B0
void sub_0000000140F9E9B0(D2Buffer140F9E9B0Strc* pBuffer)
{
    unsigned int nBytes = pBuffer->nCount ? pBuffer->nCount * pBuffer->nStride : 8;
    sub_0000000140794420(pBuffer->pData, 0x7F800000, nBytes >> 2);
}
