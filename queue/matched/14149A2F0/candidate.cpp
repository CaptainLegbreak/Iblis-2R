struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern const char g_0000000141734C00[];   // 0x0000000141734C00
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct Buffer_14149A2F0
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10

    ~Buffer_14149A2F0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};

struct Object_14149A2F0
{
    const void* pVtbl;                      // 0x00
    Buffer_14149A2F0 tBuffer;               // 0x08
};

// Deleting destructor: frees the buffer (unless borrowed), drops to the base vtable, and with bit 0 of the flags
// returns the object to the default allocator.
// 0x000000014149A2F0
Object_14149A2F0* sub_000000014149A2F0(Object_14149A2F0* pThis, unsigned nFlags)
{
    pThis->pVtbl = (char*)g_0000000141734C00;
    pThis->tBuffer.~Buffer_14149A2F0();
    pThis->pVtbl = (char*)g_000000014167F0C8;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
