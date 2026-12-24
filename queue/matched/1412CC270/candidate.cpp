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

extern const char g_000000014170D080[];   // 0x000000014170D080

struct IDeletable_1412CC270
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

struct ISource_1412CC270
{
    virtual void Slot0();
    virtual void Slot1();
    virtual IDeletable_1412CC270* Take();
};

struct Holder_1412CC270
{
    void* p00;                          // 0x00
    ISource_1412CC270* pSource;         // 0x08
};

struct Object_1412CC270
{
    const void* pVtbl;                  // 0x00
    char unk0x08[0x58];
    Holder_1412CC270* pHolder;          // 0x60
};

// Destructor: deletes what the holder's source hands back, then frees the holder.
// 0x00000001412CC270
void sub_00000001412CC270(Object_1412CC270* pObject)
{
    pObject->pVtbl = g_000000014170D080;
    Holder_1412CC270* pHolder = pObject->pHolder;
    if (pHolder)
    {
        if (pHolder->pSource)
        {
            IDeletable_1412CC270* pTaken = pHolder->pSource->Take();
            if (pTaken)
                pTaken->DeletingDestructor(1);
        }
        GetAllocator()->Free(pHolder);
    }
}
