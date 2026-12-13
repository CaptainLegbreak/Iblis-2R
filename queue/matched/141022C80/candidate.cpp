struct D2Buffer141022C80Strc
{
    unsigned int* pData;                // 0x00
    unsigned int nStride;               // 0x08
    unsigned int nCount;                // 0x0C
};

void sub_0000000140805540(unsigned int* pData, unsigned int nValue, unsigned int nCount);   // 0x0000000140805540

// Fills the buffer with +infinity float bits.
// 0x0000000141022C80
void sub_0000000141022C80(D2Buffer141022C80Strc* pBuffer)
{
    unsigned int nBytes = pBuffer->nCount ? pBuffer->nCount * pBuffer->nStride : 8;
    sub_0000000140805540(pBuffer->pData, 0x7F800000, nBytes >> 2);
}
