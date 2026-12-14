// Scalar deleting destructor: sets the vtable, frees the owned buffer, then on flag 1 frees the object through the
// lazily initialized default allocator.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern const char g_0000000141776D98[];   // 0x0000000141776D98
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
struct DefaultAllocator_0000000140B29B70
{
    const char* pVtbl;
};
extern DefaultAllocator_0000000140B29B70 g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator_415AEB00* g_0000000141F2E780;   // 0x0000000141F2E780

struct Object_0000000140B29B70
{
    const void* pVtbl;                      // 0x00
    void* pData;                            // 0x08
    unsigned long long nSize;               // 0x10
    long long nCapacity;                    // 0x18
};

// 0x0000000140B29B70
Object_0000000140B29B70* sub_0000000140B29B70(Object_0000000140B29B70* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141776D98;
    if (pThis->nCapacity >= 0)
    {
        void* pMemory = pThis->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
    if (nFlags & 1)
    {
        IAllocator_415AEB00* pAllocator = g_0000000141F2E780;
        if (!pAllocator)
        {
            g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
            pAllocator = (IAllocator_415AEB00*)&g_0000000141F2E6B8;
            g_0000000141F2E780 = pAllocator;
        }
        pAllocator->Free(pThis);
    }
    return pThis;
}
