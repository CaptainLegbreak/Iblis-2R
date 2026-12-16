// Scalar deleting destructor (compiler-made in the original): unregisters the object from its owner, destroys its
// buffer, then frees the object through the default allocator when bit 0 of the flags is set.
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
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

// The inlined global allocator getter: installs the default allocator on first use.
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

struct Inner_14132B3B0
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;

    ~Inner_14132B3B0()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Object_14132B3B0;
struct IOwner_14132B3B0
{
    virtual void Slot0();
    virtual void Remove(Object_14132B3B0* pObject);
};

extern const char g_00000001417F81F8[];   // 0x00000001417F81F8

struct Object_14132B3B0
{
    const void* pVtbl;                      // 0x00
    IOwner_14132B3B0* pOwner;               // 0x08
    Inner_14132B3B0 tBuffer;                // 0x10
};

// 0x000000014132B3B0
Object_14132B3B0* sub_000000014132B3B0(Object_14132B3B0* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001417F81F8;
    pObject->pOwner->Remove(pObject);
    pObject->tBuffer.~Inner_14132B3B0();
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
