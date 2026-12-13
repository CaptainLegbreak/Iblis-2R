// Bump allocation of nCount elements of nSize bytes from a block, rounded up to 8 bytes; when the block has no room,
// the default allocator supplies 16-byte aligned memory instead.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Block_0000000140B26B20
{
    char* pCursor;   // 0x00
    unsigned int nCapacity;   // 0x08
    char unk0x0C[0x04];
    char* pBase;   // 0x10
};

// 0x0000000140B26B20
void* sub_0000000140B26B20(Block_0000000140B26B20* pBlock, unsigned int nCount, unsigned int nSize)
{
    unsigned int nBytes = nCount * nSize;
    if (nBytes & 7)
        nBytes += 8 - (nBytes & 7);
    long long nLeft = pBlock->pBase + pBlock->nCapacity - pBlock->pCursor;
    unsigned long long nWide = nBytes;
    if ((long long)nWide < nLeft)
    {
        char* pResult = pBlock->pCursor;
        pBlock->pCursor = pResult + nWide;
        return pResult;
    }
    return sub_0000000140BB4BD0()->Alloc(nWide, 16);
}
