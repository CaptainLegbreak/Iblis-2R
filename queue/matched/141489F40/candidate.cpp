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

extern const char g_0000000141733BC8[];   // 0x0000000141733BC8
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


struct Message_14139BA60
{
    void SharedDtor();   // 0x000000014139BA60
    const void* pVtbl;          // 0x00
    Buffer_14139B9C0 tBuffer;   // 0x08
};

// Scalar deleting destructor of a sibling class sharing the 0x14139BA60 teardown: sets its own vtable, runs the shared destructor, frees the owned buffer, restores the base vtable, then frees itself on bit 0.
// 0x0000000141489F40
Message_14139BA60* sub_0000000141489F40(Message_14139BA60* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141733BC8;
    pThis->SharedDtor();
    pThis->tBuffer.~Buffer_14139B9C0();
    pThis->pVtbl = g_000000014167F0C8;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
