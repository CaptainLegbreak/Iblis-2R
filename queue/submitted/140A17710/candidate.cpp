struct IAllocator_140A17710
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Node_140A17710
{
    void* pUnk00;                           // 0x00
    void* pOwner;                           // 0x08
    void* pUnk10;                           // 0x10
    Node_140A17710* pNext;                  // 0x18
    char unk0x20[0x20];
};

// One allocation: 255 nodes behind a link to the chunk made before it.
struct Chunk_140A17710
{
    Chunk_140A17710* pPrevious;             // 0x00
    Node_140A17710 aNodes[255];             // 0x08
};

struct Pool_140A17710
{
    char unk0x00[0x30];
    IAllocator_140A17710* pAllocator;       // 0x30
    char unk0x38[8];
    Chunk_140A17710* pChunks;               // 0x40
    char unk0x48[0x50];
    unsigned long long nBytesAllocated;     // 0x98
    unsigned long long nBytesUsed;          // 0xA0

    Node_140A17710* NewNode(Node_140A17710** ppFirstFree, Node_140A17710** ppLastFree, void* pOwner);
};

// Takes a node from the free list, making a new chunk of 255 when the list is empty.
// 0x0000000140A17710
Node_140A17710* Pool_140A17710::NewNode(Node_140A17710** ppFirstFree, Node_140A17710** ppLastFree, void* pOwner)
{
    Node_140A17710* pNode = *ppFirstFree;
    if (!pNode)
    {
        Chunk_140A17710* pChunk = (Chunk_140A17710*)pAllocator->Allocate(0x4000, 0x10);
        nBytesAllocated += 0x4000;
        pNode = pChunk->aNodes;
        *ppFirstFree = pNode;
        pChunk->pPrevious = pChunks;
        nBytesUsed += sizeof(Chunk_140A17710*);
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
    nBytesUsed += sizeof(Node_140A17710);
    return pNode;
}
