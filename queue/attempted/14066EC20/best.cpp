// A string-like buffer's release: when the flag word at +0x18 is not negative (heap storage), frees the buffer at +0x08
// through the global allocator.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct sub_000000014066EC20_Buffer
{
    void* pUnk0x00;                         // 0x00
    void* pData;                            // 0x08
    unsigned long long nUnk0x10;            // 0x10
    unsigned long long nCapacity;                 // 0x18
};

inline void FreeHeap(unsigned long long nCapacity, void* pData)
{
    if (nCapacity & 0x8000000000000000ull)
        return;
    sub_0000000140BB4BD0()->Free(pData);
}

// 0x000000014066EC20
void sub_000000014066EC20(sub_000000014066EC20_Buffer* pBuffer)
{
    unsigned long long nCapacity = pBuffer->nCapacity;
    if (nCapacity & 0x8000000000000000ull)
        return;
    void* pData = pBuffer->pData;
    sub_0000000140BB4BD0()->Free(pData);
}
