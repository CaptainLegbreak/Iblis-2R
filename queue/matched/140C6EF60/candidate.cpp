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

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern const char g_00000001417320E0[];   // 0x00000001417320E0

struct Object_140C6EF60
{
    const void* pVtbl;      // 0x00
    void* _unk08[5];        // 0x08
    void* pData;            // 0x30
    long long nSize;        // 0x38
    long long nCapacity;    // 0x40
};

// Scalar deleting destructor: frees the owned buffer, restores the base vtable, then frees itself on bit 0.
// 0x0000000140C6EF60
Object_140C6EF60* sub_0000000140C6EF60(Object_140C6EF60* pThis, unsigned int nFlags)
{
    if (pThis->nCapacity >= 0)
    {
        void* pData = pThis->pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
    pThis->pVtbl = g_00000001417320E0;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
