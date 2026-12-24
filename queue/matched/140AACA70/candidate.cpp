
#include <cstring>

struct Buffer_140AACA70
{
    char* pData;                    // 0x00
    unsigned int nPosition;         // 0x08
    unsigned int nCapacity;         // 0x0C
};

// 0x0000000140AACA70
int sub_0000000140AACA70(Buffer_140AACA70* pBuffer, const void* pSource, unsigned int nSize)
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
