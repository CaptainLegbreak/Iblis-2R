extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

struct sub_0000000141445DF0_Stream
{
    char aUnk00[8];
    char* pBegin;                    // 0x08
    char* pEnd;                      // 0x10
    char aUnk18[8];
    unsigned long long nPosition;    // 0x20
};

// 0x0000000141445DF0
unsigned long long sub_0000000141445DF0(sub_0000000141445DF0_Stream* pStream, void* pDest, unsigned long long nSize, unsigned long long nOffset)
{
    unsigned long long nAvailable = pStream->pEnd - pStream->pBegin - pStream->nPosition;
    if (nOffset >= nAvailable)
        return 0;
    nAvailable -= nOffset;
    if (nSize < nAvailable)
        nAvailable = nSize;
    if (nAvailable)
        memcpy(pDest, pStream->pBegin + pStream->nPosition + nOffset, nAvailable);
    return nAvailable;
}
