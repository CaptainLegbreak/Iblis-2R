extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);

struct Buffer_140B26A70
{
    char* pData;                    // 0x00
    unsigned int nPosition;         // 0x08
    unsigned int nCapacity;         // 0x0C
};

// 0x0000000140B26A70
int sub_0000000140B26A70(Buffer_140B26A70* pBuffer, const void* pSource, unsigned int nSize)
{
    unsigned int nCopy = pBuffer->nCapacity - pBuffer->nPosition;
    if (nSize < nCopy)
    {
        nCopy = nSize;
    }
    memcpy(pBuffer->pData + pBuffer->nPosition, pSource, nCopy);
    pBuffer->nPosition += nCopy;
    return 0;
}
