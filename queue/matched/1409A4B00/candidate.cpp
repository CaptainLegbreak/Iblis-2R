struct IAllocator_1409A4B00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Node_1409A4B00
{
    void* pUnk00;                           // 0x00
    void* pOwner;                           // 0x08
    void* pUnk10;                           // 0x10
    Node_1409A4B00* pNext;                  // 0x18
    char unk0x20[0x20];
};

// One allocation: 255 nodes behind a link to the chunk made before it.
struct Chunk_1409A4B00
{
    Chunk_1409A4B00* pPrevious;             // 0x00
    Node_1409A4B00 aNodes[255];             // 0x08
};

struct Pool_1409A4B00
{
    char unk0x00[0x30];
    IAllocator_1409A4B00* pAllocator;       // 0x30
    char unk0x38[8];
    Chunk_1409A4B00* pChunks;               // 0x40
    char unk0x48[0x50];
    unsigned long long nBytesAllocated;     // 0x98
    unsigned long long nBytesUsed;          // 0xA0

    Node_1409A4B00* NewNode(Node_1409A4B00** ppFirstFree, Node_1409A4B00** ppLastFree, void* pOwner);
};

// Takes a node from the free list, making a new chunk of 255 when the list is empty.
// 0x00000001409A4B00
Node_1409A4B00* Pool_1409A4B00::NewNode(Node_1409A4B00** ppFirstFree, Node_1409A4B00** ppLastFree, void* pOwner)
{
    Node_1409A4B00* pNode = *ppFirstFree;
    if (!pNode)
    {
        Chunk_1409A4B00* pChunk = (Chunk_1409A4B00*)pAllocator->Allocate(0x4000, 0x10);
        nBytesAllocated += 0x4000;
        pNode = pChunk->aNodes;
        *ppFirstFree = pNode;
        pChunk->pPrevious = pChunks;
        nBytesUsed += sizeof(Chunk_1409A4B00*);
        pChunks = pChunk;
        pNode[254].pNext = nullptr;
        *ppLastFree = &pNode[254];
        for (unsigned int i = 1; i < 255; ++i)
            pNode[i - 1].pNext = &pNode[i];
    }
    pNode->pOwner = pOwner;
    *ppFirstFree = pNode->pNext;
    if (!pNode->pNext)
        *ppLastFree = nullptr;
    nBytesUsed += sizeof(Node_1409A4B00);
    return pNode;
}
