#include <cstring>

struct IReader_140B28FA0
{
    virtual void Slot0();
    virtual bool Read(void* pDest, unsigned long long nOffset, unsigned long long nSize, unsigned long long* pRead);
};

struct AlignedReader_140B28FA0
{
    char pad00[0x18];
    char aReader[0x48 - 0x18];              // 0x18, an IReader
    void* pBuffer;                          // 0x48
    unsigned long long nAlignMask;          // 0x50

    IReader_140B28FA0* Reader() { return reinterpret_cast<IReader_140B28FA0*>(aReader); }
    bool sub_0000000140B28FA0(void* pDest, unsigned long long nOffset, unsigned long long nSize, unsigned long long* pRead);
};

// Reads through the aligned bounce buffer, a megabyte at a time, unless the destination and the size are aligned already.
// 0x0000000140B28FA0
bool AlignedReader_140B28FA0::sub_0000000140B28FA0(void* pDest, unsigned long long nOffset, unsigned long long nSize, unsigned long long* pRead)
{
    if ((nAlignMask & ((unsigned long long)pDest | nSize)) == 0)
        return Reader()->Read(pDest, nOffset, nSize, pRead);
    if (!pBuffer)
        return false;
    unsigned long long nTotal = 0;
    bool bOk = true;
    while (nSize)
    {
        unsigned long long nChunk = nSize < 0x100000 ? nSize : 0x100000;
        unsigned long long nAligned = nChunk;
        if (nChunk & nAlignMask)
            nAligned = (nChunk + nAlignMask) & ~nAlignMask;
        unsigned long long nGot;
        bOk = Reader()->Read(pBuffer, nOffset, nAligned, &nGot);
        if (!bOk)
            break;
        nGot = nAligned < nChunk ? nAligned : nChunk;
        memcpy(pDest, pBuffer, nGot);
        pDest = (char*)pDest + nGot;
        nOffset += nGot;
        nSize -= nGot;
        nTotal += nGot;
        if (nGot < nChunk)
            break;
    }
    if (!pRead)
        return nSize == 0;
    *pRead = nTotal;
    return bOk;
}
