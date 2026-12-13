struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

typedef void* (*AllocFn1409ABCE0)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl1409ABCE0 { void* pSlot0; AllocFn1409ABCE0 pfnAlloc; };

struct Buffer_1409ABCE0
{
    void** pData;                           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit is a flag
};

// Makes room for nCount pointers: allocates a new 16-byte aligned block when the capacity is smaller, and returns the data.
// 0x00000001409ABCE0
void** sub_00000001409ABCE0(Buffer_1409ABCE0* pBuffer, unsigned long long nCount)
{
    if (nCount > (pBuffer->nCapacity & 0x7FFFFFFFFFFFFFFFull))
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        AllocFn1409ABCE0 pfnAlloc = (*(AllocatorVtbl1409ABCE0**)pAllocator)->pfnAlloc;
        void** pData = (void**)pfnAlloc(pAllocator, nCount * 8, 0x10);
        pBuffer->pData = pData;
        pBuffer->nCapacity = nCount & 0x7FFFFFFFFFFFFFFFull;
        return pData;
    }
    return pBuffer->pData;
}
