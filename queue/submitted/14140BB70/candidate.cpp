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

extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern void* g_000000014180BB18[];   // 0x000000014180BB18

struct SubMessage_14140BB70
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

struct Message_14140BB70
{
    const void* pVtbl;                      // 0x00
    char* pUnknownData;                     // 0x08 (unknown fields: a string)
    unsigned long long nUnknownSize;        // 0x10
    long long nUnknownCapacity;             // 0x18 (negative: storage not owned)
    char pad20[0x20];
    SubMessage_14140BB70* pSub;              // 0x40
};

extern Message_14140BB70* g_0000000141E108A8;   // 0x0000000141E108A8
// iblis: differs default instance pointer; this message's type is needed for the comparison

// Scalar deleting destructor (lite message): deletes the sub-message unless this is the default instance,
// frees the unknown-field string, falls back to MessageLite's vtable and frees the object when asked.
// 0x000000014140BB70
Message_14140BB70* sub_000000014140BB70(Message_14140BB70* pThis, unsigned int nFlags)
{
    // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
    if (pThis != g_0000000141E108A8)
    {
        pThis->pVtbl = g_000000014180BB18;
        if (pThis->pSub)
            pThis->pSub->DeletingDestructor(1);
    }
    else
        pThis->pVtbl = g_000000014180BB18;
    if (pThis->nUnknownCapacity >= 0)
    {
        void* pMemory = pThis->pUnknownData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
    pThis->pVtbl = g_000000014176C5F0;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
