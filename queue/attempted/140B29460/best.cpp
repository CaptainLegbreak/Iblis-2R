struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}
struct IAllocator_415AEB00;
struct IAllocatorVtbl_415AEB00
{
    void* apSlots[4];
    void (*pfnFree)(IAllocator_415AEB00* pThis, void* pMemory);   // 0x20
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_415AEB00* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_140B29460
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

inline void FreeBuffer(Buffer_140B29460& buffer)
{
    if (buffer.nCapacity >= 0)
    {
        void* pMemory = buffer.pData;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        pAllocator->pVtbl->pfnFree(pAllocator, pMemory);
    }
}

struct Object_140B29460
{
    const void* pVtbl;                  // 0x000
    Buffer_140B29460 tBuffer;           // 0x008
    char pad020[0x138 - 0x020];
    void* pChild;                       // 0x138
};
extern const char g_0000000141776C30[];   // 0x0000000141776C30
void sub_0000000140B1FE80(void* pChild);   // 0x0000000140B1FE80

// Scalar deleting destructor: releases the child at 0x138, frees the buffer at 0x08, then frees itself when bit 0 is set.
// 0x0000000140B29460
Object_140B29460* sub_0000000140B29460(Object_140B29460* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_0000000141776C30;
    sub_0000000140B1FE80(pObject->pChild);
    FreeBuffer(pObject->tBuffer);
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
