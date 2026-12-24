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

extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern const char g_000000014171AEC8[];   // 0x000000014171AEC8

struct SubMessage_141355970
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

struct IObject
{
    const void* pVtbl;                      // 0x00
    char* pUnknownData;                     // 0x08 (unknown fields: a string)
    unsigned long long nUnknownSize;        // 0x10
    long long nUnknownCapacity;             // 0x18 (negative: storage not owned)
    char pad20[0x18];
    SubMessage_141355970* pSub;              // 0x38
};

extern IObject* SetLimitedTimeEventStatusRequest_default_instance_;   // 0x0000000141D21588

// Scalar deleting destructor (lite message): deletes the sub-message unless this is the default instance,
// frees the unknown-field string, falls back to MessageLite's vtable and frees the object when asked.
// 0x0000000141355970
IObject* sub_0000000141355970(IObject* pThis, unsigned int nFlags)
{
    // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
    if (pThis != SetLimitedTimeEventStatusRequest_default_instance_)
    {
        pThis->pVtbl = g_000000014171AEC8;
        if (pThis->pSub)
            pThis->pSub->DeletingDestructor(1);
    }
    else
        pThis->pVtbl = g_000000014171AEC8;
    if (pThis->nUnknownCapacity >= 0)
    {
        void* pMemory = pThis->pUnknownData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
    pThis->pVtbl = g_000000014167F0C8;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
