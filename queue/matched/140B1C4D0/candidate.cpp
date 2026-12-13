void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

struct sub_140B1C4D0_Buffer
{
    char* pData;
    unsigned int nSize;
};

// 0x0000000140B1C4D0
int sub_0000000140B1C4D0(sub_140B1C4D0_Buffer* pBuffer, const void* pSrc, unsigned int nBytes)
{
    memcpy(pBuffer->pData + pBuffer->nSize, pSrc, nBytes);
    pBuffer->nSize += nBytes;
    return 0;
}
