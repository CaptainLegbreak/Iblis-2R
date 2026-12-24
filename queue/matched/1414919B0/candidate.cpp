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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// The inlined operator delete: installs the default allocator on first use.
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

extern void* g_0000000141734568[];   // 0x0000000141734568
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct Buffer_14139B9C0
{
    void* pData;            // 0x00
    long long nSize;        // 0x08
    long long nCapacity;    // 0x10, negative: storage not owned
    ~Buffer_14139B9C0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Message_141491A50
{
    void SharedDtor();   // 0x0000000141491A50
    const void* pVtbl;          // 0x00
    Buffer_14139B9C0 tBuffer;   // 0x08
};


// Scalar deleting destructor in the Object_14139B9C0 family: sets its own vtable, runs its teardown at 0x141491A50, frees the owned buffer, restores the base vtable, then frees itself on bit 0.
// 0x00000001414919B0
Message_141491A50* sub_00000001414919B0(Message_141491A50* pThis, unsigned int nFlags)
{
    pThis->pVtbl = (const void*)g_0000000141734568;
    pThis->SharedDtor();
    pThis->tBuffer.~Buffer_14139B9C0();
    pThis->pVtbl = g_000000014167F0C8;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
