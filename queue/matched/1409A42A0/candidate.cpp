struct Node_1409A4970
{
    void* p00;                          // 0x00
    void* p08;                          // 0x08
    void* p10;                          // 0x10
    unsigned long long nElements;       // 0x18
    unsigned long long nBytes;          // 0x20
    void* p28;                          // 0x28
    void* p30;                          // 0x30
    void* pTag;                         // 0x38
};

struct Pool_1409A4970
{
    Node_1409A4970* NewNode(Node_1409A4970** ppFirstFree, Node_1409A4970** ppLastFree, void* pOwner);   // 0x00000001409A4970
    virtual void Slot0();
    virtual bool AllocateBlock(void** ppMemory, void** ppTag, unsigned long long nElements);

    char aPad08[0x58 - 0x08];
    Node_1409A4970* pHead;             // 0x58
    Node_1409A4970* pTail;             // 0x60
    char aPad68[0x78 - 0x68];
    unsigned int nElementSize;          // 0x78
    unsigned int nMinElements;          // 0x7C
    char aPad80[0x88 - 0x80];
    unsigned long long nTotalBytes;     // 0x88
    char aPad90[0xA8 - 0x90];
    int nFailures;                      // 0xA8
};


// Adds a chunk big enough for nBytes (at least the pool's minimum element count) and returns it, or null when the
// block could not be had.
// 0x00000001409A42A0
Node_1409A4970* sub_00000001409A42A0(Pool_1409A4970* pPool, unsigned long long nBytes)
{
    unsigned long long nElements = nBytes / pPool->nElementSize;
    if (nElements * pPool->nElementSize < nBytes)
        ++nElements;
    unsigned long long nMin = pPool->nMinElements;
    if (nElements >= nMin)
        nMin = nElements;
    void* pMemory;
    void* pTag;
    if (!pPool->AllocateBlock(&pMemory, &pTag, nMin))
    {
        ++pPool->nFailures;
        return nullptr;
    }
    Node_1409A4970* pChunk = pPool->NewNode(&pPool->pHead, &pPool->pTail, pMemory);
    pChunk->p08 = nullptr;
    pChunk->p10 = nullptr;
    pChunk->nElements = nMin;
    unsigned long long nChunkBytes = pPool->nElementSize * nMin;
    pChunk->p28 = nullptr;
    pChunk->nBytes = nChunkBytes;
    pChunk->p30 = nullptr;
    pChunk->pTag = pTag;
    pPool->nTotalBytes += nChunkBytes;
    return pChunk;
}
