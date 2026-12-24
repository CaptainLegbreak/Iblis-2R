// Opens a gap of nLength bytes at nOffset in a growable byte buffer, copies pSource into it and returns the gap.
struct Array_1400CCB80
{
    char aUnk00[0x08];
    char* pData;                            // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14
};

extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

void Reset(Array_1400CCB80* pArray, unsigned int nMinCapacity);   // 0x00000001400CCB80

// 0x0000000140AC4DA0
char* sub_0000000140AC4DA0(Array_1400CCB80* pBuffer, unsigned int nOffset, const void* pSource, unsigned int nLength)
{
    if (pBuffer->nSize + nLength > pBuffer->nCapacity)
        Reset(pBuffer, pBuffer->nSize + nLength);
    unsigned int nTail = pBuffer->nSize - nOffset;
    if (nTail)
        memcpy(pBuffer->pData + nOffset + nLength, pBuffer->pData + nOffset, nTail);
    pBuffer->nSize += nLength;
    unsigned long long nCopy = nLength;
    char* pGap = pBuffer->pData + nOffset;
    if (nCopy)
        memcpy(pGap, pSource, nCopy);
    return pGap;
}
