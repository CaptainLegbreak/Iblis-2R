void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0

struct sub_140AA2600_Buffer
{
    char* pData;
    unsigned int nSize;
};

// 0x0000000140AA2600
int sub_0000000140AA2600(sub_140AA2600_Buffer* pBuffer, const void* pSrc, unsigned int nBytes)
{
    memcpy(pBuffer->pData + pBuffer->nSize, pSrc, nBytes);
    pBuffer->nSize += nBytes;
    return 0;
}
