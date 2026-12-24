extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned __int64 nSize);
#pragma intrinsic(memcpy)

struct MemoryReader_1413B7730
{
    void* pVtable;
    char* pBegin;              // +0x08
    char* pEnd;                // +0x10
    char* pUnused;             // +0x18
    unsigned __int64 nOffset;  // +0x20

    unsigned __int64 Read(void* pDest, unsigned __int64 nSize);
};

// 0x00000001413B7730
unsigned __int64 MemoryReader_1413B7730::Read(void* pDest, unsigned __int64 nSize)
{
    unsigned __int64 nAvailable = pEnd - pBegin - nOffset;
    unsigned __int64 nCount = nSize < nAvailable ? nSize : nAvailable;
    if (nCount)
    {
        memcpy(pDest, pBegin + nOffset, nCount);
    }
    nOffset += nCount;
    return nCount;
}
