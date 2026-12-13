extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned __int64 nSize);
#pragma intrinsic(memcpy)

struct MemoryReader_141445D70
{
    void* pVtable;
    char* pBegin;              // +0x08
    char* pEnd;                // +0x10
    char* pUnused;             // +0x18
    unsigned __int64 nOffset;  // +0x20

    unsigned __int64 Read(void* pDest, unsigned __int64 nSize);
};

// 0x0000000141445D70
unsigned __int64 MemoryReader_141445D70::Read(void* pDest, unsigned __int64 nSize)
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
