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

extern const char g_00000001417FAA40[];   // 0x00000001417FAA40

struct IDeletable_1413578A0
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

struct ISource_1413578A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual IDeletable_1413578A0* Take();
};

struct Holder_1413578A0
{
    void* p00;                          // 0x00
    ISource_1413578A0* pSource;         // 0x08
};

struct Object_1413578A0
{
    const void* pVtbl;                  // 0x00
    char unk0x08[0x58];
    Holder_1413578A0* pHolder;          // 0x60
};

// Destructor: deletes what the holder's source hands back, then frees the holder.
// 0x00000001413578A0
void sub_00000001413578A0(Object_1413578A0* pObject)
{
    pObject->pVtbl = g_00000001417FAA40;
    Holder_1413578A0* pHolder = pObject->pHolder;
    if (pHolder)
    {
        if (pHolder->pSource)
        {
            IDeletable_1413578A0* pTaken = pHolder->pSource->Take();
            if (pTaken)
                pTaken->DeletingDestructor(1);
        }
        GetAllocator()->Free(pHolder);
    }
}
