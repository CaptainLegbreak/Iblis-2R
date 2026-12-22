extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct Stream_140B290E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual bool Write(const void* pData, long long nOffset, unsigned long long nSize);
};

// Writes through to a stream that needs aligned buffers and sizes: aligned writes go straight through, others are
// copied through the staging buffer a megabyte at a time with the size rounded up to the alignment.
struct AlignedWriter_140B290E0
{
    char a00[0x18];
    Stream_140B290E0 tStream;           // 0x18
    char a20[0x20];
    long long nEnd;                     // 0x40
    char* pBuffer;                      // 0x48
    unsigned long long nAlignMask;      // 0x50

    bool Write(const char* pData, long long nOffset, unsigned long long nSize);
};

// 0x0000000140B290E0
bool AlignedWriter_140B290E0::Write(const char* pData, long long nOffset, unsigned long long nSize)
{
    if (((reinterpret_cast<unsigned long long>(pData) | nSize) & nAlignMask) == 0)
        return tStream.Write(pData, nOffset, nSize);
    if (!pBuffer)
        return false;
    bool bWritten = true;
    while (nSize)
    {
        const unsigned long long nChunk = nSize < 0x100000 ? nSize : 0x100000;
        memcpy(pBuffer, pData, nChunk);
        pData += nChunk;
        unsigned long long nPadded = nChunk;
        if (nChunk & nAlignMask)
            nPadded = (nAlignMask + nChunk) & ~nAlignMask;
        bWritten = tStream.Write(pBuffer, nOffset, nPadded);
        if (!bWritten)
            break;
        nOffset += nChunk;
        nSize -= nChunk;
    }
    if (nOffset > nEnd)
        nEnd = nOffset;
    return bWritten;
}
