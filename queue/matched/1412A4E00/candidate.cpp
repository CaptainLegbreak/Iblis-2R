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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// The inlined global allocator getter: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Inner_1412A4E00
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;

    ~Inner_1412A4E00()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Object_1412A4E00;
struct IOwner_1412A4E00
{
    virtual void Slot0();
    virtual void Remove(Object_1412A4E00* pObject);
};

extern const char g_000000014170ABE8[];   // 0x000000014170ABE8

struct Object_1412A4E00
{
    const void* pVtbl;                      // 0x00
    IOwner_1412A4E00* pOwner;               // 0x08
    Inner_1412A4E00 tBuffer;                // 0x10
};

// 0x00000001412A4E00
Object_1412A4E00* sub_00000001412A4E00(Object_1412A4E00* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_000000014170ABE8;
    pObject->pOwner->Remove(pObject);
    pObject->tBuffer.~Inner_1412A4E00();
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
