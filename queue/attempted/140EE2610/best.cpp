// Fills this index buffer from a source stream, starting at the request's first index: as many groups as fit in
// the room left and in the request's limit, capped by the source's groups past the request's base; any groups the
// source cannot give are zeroed. 32-bit or 16-bit indices by this buffer's format.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

class Source_140EE2610
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Read16(unsigned short* pDest, unsigned int nGroups, unsigned short nBase);   // +0x10
    virtual void Read32(unsigned int* pDest, unsigned int nGroups, unsigned int nBase);       // +0x18

    unsigned int nUnused08;                 // 0x08
    unsigned int nSourceStride;             // 0x0C
    unsigned int nStride;                   // 0x10
};

struct Limit_140EE2610
{
    char pad0x00[0x10];
    unsigned int nMaxGroups;                // 0x10
};

struct Request_140EE2610
{
    char pad0x00[0x08];
    Source_140EE2610* pSource;              // 0x08
    Limit_140EE2610* pLimit;                // 0x10
    char pad0x18[0x04];
    unsigned int nBase;                     // 0x1C
    unsigned int nFirst;                    // 0x20
};

struct IndexBuffer_140EE2610
{
    char pad0x00[0x10];
    void* pIndices;                         // 0x10
    unsigned int nSize;                     // 0x18
    unsigned int nSourceSize;               // 0x1C, -1 when unbounded
    bool b32Bit;                            // 0x20

    void Fill(const Request_140EE2610* pRequest);
};

// 0x0000000140EE2610
void IndexBuffer_140EE2610::Fill(const Request_140EE2610* pRequest)
{
    Source_140EE2610* pSource = pRequest->pSource;
    const unsigned int nFirst = pRequest->nFirst;
    const unsigned int nMax = pRequest->pLimit->nMaxGroups;
    if (nFirst >= nSize)
        return;
    const unsigned int nSourceSize = this->nSourceSize;
    const unsigned int nFit = (nSize - nFirst) / pSource->nStride;
    const unsigned int nGroups = nFit >= nMax ? nMax : nFit;
    const unsigned int nBase = pRequest->nBase;
    const unsigned int nAvailable = nBase < nSourceSize ? (nSourceSize - nBase) / pSource->nSourceStride : 0;
    unsigned int nRead = nGroups;
    if (nSourceSize != 0xFFFFFFFF && nAvailable < nGroups)
        nRead = nAvailable;
    if (b32Bit)
    {
        pSource->Read32((unsigned int*)pIndices + nFirst, nRead, nBase);
        if (nRead < nGroups)
            memset((unsigned int*)pIndices + (nRead * pSource->nStride + pRequest->nFirst), 0, (unsigned long long)(nGroups - nRead) * pSource->nStride * sizeof(unsigned int));
    }
    else
    {
        pSource->Read16((unsigned short*)pIndices + nFirst, nRead, (unsigned short)nBase);
        if (nRead < nGroups)
            memset((unsigned short*)pIndices + (nRead * pSource->nStride + pRequest->nFirst), 0, (unsigned long long)(nGroups - nRead) * pSource->nStride * sizeof(unsigned short));
    }
}
