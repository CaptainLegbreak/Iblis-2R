struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
    ~Buffer()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

// A ring of blocks of eight buffers.
struct BufferDeque_0000000140518220
{
    Buffer** ppBlocks;              // 0x00
    unsigned long long nBlockCount; // 0x08
    unsigned long long nOffset;     // 0x10
    unsigned long long nSize;       // 0x18
};

// 0x0000000140518220
void sub_0000000140518220(BufferDeque_0000000140518220* pDeque)
{
    unsigned long long nBlock = (pDeque->nOffset >> 3) & (pDeque->nBlockCount - 1);
    Buffer* pFront = &pDeque->ppBlocks[nBlock][pDeque->nOffset & 7];
    pFront->~Buffer();
    --pDeque->nSize;
    ++pDeque->nOffset;
}
