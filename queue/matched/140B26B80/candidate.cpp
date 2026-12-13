struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Arena_140B26B80
{
    char _pad00[0x08];
    unsigned int nSize;             // 0x08
    char _pad0C[0x04];
    char* pBuffer;                  // 0x10

    void sub_0000000140B26B80(void* pMemory);
};

// Frees a block unless it lies inside the arena's own buffer.
// 0x0000000140B26B80
void Arena_140B26B80::sub_0000000140B26B80(void* pMemory)
{
    if ((char*)pMemory < pBuffer || (char*)pMemory >= pBuffer + nSize)
    {
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}
